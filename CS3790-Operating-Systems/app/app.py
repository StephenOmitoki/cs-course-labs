"""
CS3790 Operating Systems - lab programs running in the browser.

Each tab compiles one of the original C++ lab programs with g++ (the source
files are read from the course folder and never changed), runs it with the
input chosen on the page, and shows what the program printed.
"""

import os
import re
import select
import signal
import subprocess
import tempfile
import time
from pathlib import Path

import pandas as pd
import streamlit as st


# ------------------------------------------------------------------
# Paths
# ------------------------------------------------------------------
APP_DIR = Path(__file__).resolve().parent
COURSE_DIR = APP_DIR.parent                     # CS3790-Operating-Systems/
BUILD_ROOT = Path(tempfile.gettempdir()) / "cs3790_builds"

# Limits for every program run
RUN_TIMEOUT = 10          # seconds
MAX_OUTPUT = 300_000      # bytes of output kept before the program is stopped


# ------------------------------------------------------------------
# Compiling and running
# ------------------------------------------------------------------
@st.cache_resource(show_spinner="Compiling C++ source with g++ ...")
def compile_program(group, output_name, sources):
    """Compile the given .cpp files (paths relative to the course folder)
    into BUILD_ROOT/group/output_name. Runs once per server, then cached.
    Returns a dict with ok, path and the compiler log."""
    out_dir = BUILD_ROOT / group
    out_dir.mkdir(parents=True, exist_ok=True)
    binary = out_dir / output_name

    command = ["g++", "-std=c++17", "-O2"]
    command += [str(COURSE_DIR / s) for s in sources]
    command += ["-o", str(binary)]

    try:
        result = subprocess.run(command, capture_output=True, text=True, timeout=120)
    except FileNotFoundError:
        return {"ok": False, "path": None, "log": "g++ was not found on this server."}

    log = (result.stdout + result.stderr).strip()
    return {"ok": result.returncode == 0, "path": str(binary), "log": log}


def get_build(group, output_name, sources):
    """Return the cached build, compiling again if the binary has gone
    missing from the temp folder."""
    build = compile_program(group, output_name, sources)
    if build["ok"] and not Path(build["path"]).exists():
        compile_program.clear()
        build = compile_program(group, output_name, sources)
    return build


def stop_process_group(proc):
    """Kill the program and every child it forked (they share one group)."""
    try:
        os.killpg(proc.pid, signal.SIGKILL)
    except (ProcessLookupError, PermissionError):
        pass
    try:
        proc.wait(timeout=5)
    except subprocess.TimeoutExpired:
        pass


def run_program(command, cwd, stdin_text="", timeout=RUN_TIMEOUT):
    """Run a compiled program and collect stdout and stderr together.

    The program runs in its own process group so that it and any children
    it forks are cleaned up when it finishes, runs out of time, or prints
    more than MAX_OUTPUT bytes.

    Returns (text, chunks, reason):
      text   - everything the program printed
      chunks - list of (seconds since start, text) as the output arrived
      reason - "finished", "time" or "output"
    """
    start = time.monotonic()
    deadline = start + timeout

    proc = subprocess.Popen(
        command,
        cwd=cwd,
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        start_new_session=True,
    )

    # Hand the program all of its keyboard input at once, then close stdin.
    try:
        proc.stdin.write(stdin_text.encode())
        proc.stdin.close()
    except BrokenPipeError:
        pass

    chunks = []
    total = 0
    reason = "finished"
    fd = proc.stdout.fileno()

    while True:
        remaining = deadline - time.monotonic()
        if remaining <= 0:
            reason = "time"
            break
        ready, _, _ = select.select([fd], [], [], remaining)
        if not ready:
            continue
        data = os.read(fd, 4096)
        if not data:                       # end of output
            break
        chunks.append((time.monotonic() - start, data.decode(errors="replace")))
        total += len(data)
        if total >= MAX_OUTPUT:
            reason = "output"
            break

    if reason == "finished":
        try:
            proc.wait(timeout=max(0.1, deadline - time.monotonic()))
        except subprocess.TimeoutExpired:
            reason = "time"
    stop_process_group(proc)
    proc.stdout.close()

    text = "".join(piece for _, piece in chunks)
    return text, chunks, reason


def show_stop_reason(reason):
    """Explain why a run ended early, if it did."""
    if reason == "time":
        st.warning(f"The program was stopped after {RUN_TIMEOUT} seconds.")
    elif reason == "output":
        st.warning(
            "The program was stopped because it printed too much output. "
            "This usually means it kept asking for more input than was given."
        )


def trim(text, limit=20_000):
    """Keep long output readable on the page."""
    if len(text) <= limit:
        return text
    return text[:limit] + f"\n... ({len(text) - limit} more characters not shown)"


def show_compile_error(build):
    st.error("This program did not compile on the server.")
    st.code(build["log"] or "(no compiler output)", language="text")


def read_source(relative_path):
    return (COURSE_DIR / relative_path).read_text(errors="replace")


def show_source(relative_paths):
    """Show the original source files in a collapsed section."""
    with st.expander("Source code"):
        for rel in relative_paths:
            st.caption(f"CS3790-Operating-Systems/{rel}")
            st.code(read_source(rel), language="cpp", line_numbers=True)


# ------------------------------------------------------------------
# Page header
# ------------------------------------------------------------------
@st.cache_resource
def compiler_version():
    """First line of `g++ --version`, or None when g++ is missing."""
    try:
        result = subprocess.run(["g++", "--version"], capture_output=True, text=True, timeout=30)
    except (OSError, subprocess.TimeoutExpired):
        return None
    lines = result.stdout.splitlines()
    return lines[0] if result.returncode == 0 and lines else None


def show_compiler():
    """Say which compiler builds the programs, or that none was found."""
    version = compiler_version()
    if version:
        st.caption("Compiler on this server: " + version)
    else:
        st.warning("g++ was not found on this server, so the programs can't be compiled right now.")


st.set_page_config(page_title="CS3790 Operating Systems labs", layout="wide")

st.title("CS3790 Operating Systems labs")
st.write(
    "C++ programs from my Operating Systems course. Each tab compiles the "
    "original source file with g++ on this server and runs it with the "
    "input you choose. The source files are not modified."
)
show_compiler()

tab_rr, tab_bank, tab_mem, tab_sml, tab_fork, tab_read = st.tabs(
    [
        "Round-robin scheduler",
        "Banker's algorithm",
        "Memory allocation",
        "Simpletron",
        "fork() and wait()",
        "Systems programs (read only)",
    ]
)


# ------------------------------------------------------------------
# 1. Round-robin scheduler
# ------------------------------------------------------------------
with tab_rr:
    st.subheader("Round-robin scheduler with signals")
    st.write(
        "`scheduler.cpp` forks three children and turns each one into "
        "`period.cpp` with `execl()`. Each child prints its letter (A, B or C) "
        "in a loop. The parent stops every child but one with `SIGSTOP`, then "
        "a `SIGALRM` every 3 seconds stops the running child and continues "
        "the next one with `SIGCONT`. For the first second all three children "
        "run at once, before the parent starts scheduling."
    )

    seconds = st.slider("How long to let the scheduler run (seconds)", 4, 10, 10)

    if st.button("Run scheduler", key="rr_run"):
        build_sched = get_build(
            "round_robin", "scheduler", ("Round-Robin-Scheduler/scheduler.cpp",)
        )
        build_period = get_build(
            "round_robin", "period", ("Round-Robin-Scheduler/period.cpp",)
        )
        if not build_sched["ok"]:
            show_compile_error(build_sched)
        elif not build_period["ok"]:
            show_compile_error(build_period)
        else:
            # scheduler.cpp runs "./period", so start it in the build folder.
            build_dir = str(Path(build_sched["path"]).parent)
            with st.spinner(f"Running for {seconds} seconds ..."):
                text, chunks, reason = run_program(
                    [build_sched["path"]], cwd=build_dir, timeout=seconds
                )

            st.caption(
                f"Stopped after {seconds} seconds (the scheduler loops forever). "
                "All child processes were stopped with it."
            )

            # Count letters in quarter-second buckets to see who had the CPU.
            bucket = 0.25
            counts = {}
            for t, piece in chunks:
                key = round(int(t / bucket) * bucket, 2)
                row = counts.setdefault(key, {"A": 0, "B": 0, "C": 0})
                for ch in piece:
                    if ch in row:
                        row[ch] += 1

            if counts:
                df = pd.DataFrame.from_dict(counts, orient="index").sort_index()
                df.index.name = "seconds"
                st.write("Letters printed per quarter second:")
                st.bar_chart(df)

                # Turn the buckets into time slices: which letter was printing.
                slices = []
                for t, row in df.iterrows():
                    busy = [k for k in "ABC" if row[k] > 0]
                    who = "+".join(busy) if len(busy) > 1 else (busy[0] if busy else "-")
                    if slices and slices[-1]["Running"] == who:
                        slices[-1]["To (s)"] = round(t + bucket, 2)
                    else:
                        slices.append({"Running": who, "From (s)": t, "To (s)": round(t + bucket, 2)})
                st.write("Time slices:")
                st.dataframe(pd.DataFrame(slices), hide_index=True)

            # Raw output, wrapped so it fits on screen.
            wrapped = "\n".join(text[i:i + 80] for i in range(0, len(text), 80))
            st.write("Raw output:")
            st.code(trim(wrapped) or "(no output)", language="text")

    show_source(["Round-Robin-Scheduler/scheduler.cpp", "Round-Robin-Scheduler/period.cpp"])


# ------------------------------------------------------------------
# 2. Banker's algorithm
# ------------------------------------------------------------------
DEFAULT_REQUESTS = "0 0 3 0\n4 0 1 0\n1 1 2 2\n3 3 0 0\n3 0 1 0"

with tab_bank:
    st.subheader("Banker's algorithm for deadlock avoidance")
    st.write(
        "`bankers.cpp` reads `input.txt` (number of processes, number of "
        "resource types, the MAX matrix, then the AVAILABLE vector). For each "
        "request it checks Request <= Need and Request <= Available, makes a "
        "tentative allocation, runs the safety algorithm, and either grants "
        "the request or rolls it back."
    )

    col_file, col_req = st.columns(2)
    with col_file:
        input_txt = st.text_area(
            "input.txt",
            value=read_source("Bankers/input.txt"),
            height=220,
            max_chars=2000,
            key="bank_input",
        )
    with col_req:
        requests_txt = st.text_area(
            "Requests, one per line: process id, then one number per resource",
            value=DEFAULT_REQUESTS,
            height=220,
            max_chars=2000,
            key="bank_requests",
        )

    if st.button("Run Banker's algorithm", key="bank_run"):
        # Check the input file has the numbers the program expects.
        numbers = re.findall(r"-?\d+", input_txt)
        problem = ""
        n_proc = n_res = 0
        if len(numbers) < 2:
            problem = "input.txt needs the number of processes and resource types first."
        else:
            n_proc, n_res = int(numbers[0]), int(numbers[1])
            needed = 2 + n_proc * n_res + n_res
            if not (1 <= n_proc <= 20 and 1 <= n_res <= 10):
                problem = "Use 1 to 20 processes and 1 to 10 resource types."
            elif len(numbers) < needed:
                problem = (
                    f"input.txt has {len(numbers)} numbers; {n_proc} processes and "
                    f"{n_res} resources need {needed}."
                )

        # Check each request line and build the keyboard input for the program.
        stdin_lines = []
        request_labels = []
        if not problem:
            for line_no, line in enumerate(requests_txt.splitlines(), start=1):
                parts = line.split()
                if not parts:
                    continue
                try:
                    values = [int(p) for p in parts]
                except ValueError:
                    problem = f"Request line {line_no} must contain whole numbers only."
                    break
                process, request = values[0], values[1:]
                if not 0 <= process < n_proc:
                    problem = f"Request line {line_no}: process id must be 0 to {n_proc - 1}."
                    break
                if len(request) != n_res:
                    problem = f"Request line {line_no}: give exactly {n_res} resource numbers."
                    break
                stdin_lines.append(str(process))
                stdin_lines.append(" ".join(str(v) for v in request))
                request_labels.append(f"P{process} asks for {request}")
            stdin_lines.append("-1")          # -1 quits the program

        if problem:
            st.error(problem)
        else:
            build = get_build("bankers", "bankers", ("Bankers/bankers.cpp",))
            if not build["ok"]:
                show_compile_error(build)
            else:
                # The program opens "input.txt" in its working folder.
                with tempfile.TemporaryDirectory() as work:
                    Path(work, "input.txt").write_text(input_txt)
                    text, _, reason = run_program(
                        [build["path"]], cwd=work, stdin_text="\n".join(stdin_lines) + "\n"
                    )
                show_stop_reason(reason)

                # Pick out the program's verdict for each request, in order.
                verdicts = re.findall(
                    r"(SAFE STATE: Request granted\.|UNSAFE STATE: Request denied\. Rolling back\."
                    r"|ERROR: Request exceeds [^\n]*|Invalid request: [^\n]*)",
                    text,
                )
                if request_labels:
                    rows = []
                    for i, label in enumerate(request_labels):
                        rows.append({
                            "Request": label,
                            "Result": verdicts[i] if i < len(verdicts) else "",
                        })
                    st.write("Result of each request:")
                    st.dataframe(pd.DataFrame(rows), hide_index=True)

                st.write("Program output:")
                st.code(trim(text) or "(no output)", language="text")

    show_source(["Bankers/bankers.cpp"])


# ------------------------------------------------------------------
# 3. Memory allocation simulator
# ------------------------------------------------------------------
with tab_mem:
    st.subheader("Memory allocation simulator")
    st.write(
        "`main.cpp` and `memorysim.cpp` simulate 1000 units of memory for "
        "1000 clock ticks. Every 10 ticks a request arrives for a random "
        "block (50 to 350 units) with a random lease (40 to 70 ticks). The "
        "first free block that is big enough is used. Expired leases go back "
        "to the free list, neighbouring free blocks are merged, and a request "
        "that cannot be met triggers a merge. The random seed is fixed in the "
        "source (`srand(1)`), so every run gives the same result."
    )

    show_raw = st.checkbox("Show the program's raw output", value=True, key="mem_raw")

    if st.button("Run simulation", key="mem_run"):
        build = get_build(
            "memsim", "memsim",
            ("Memory-Simulation/main.cpp", "Memory-Simulation/memorysim.cpp"),
        )
        if not build["ok"]:
            show_compile_error(build)
        else:
            with tempfile.TemporaryDirectory() as work:
                text, _, reason = run_program([build["path"]], cwd=work)
            show_stop_reason(reason)

            # Summary numbers from the report lines ("Name: value").
            report = dict(re.findall(r"^([A-Za-z -]+): ([\d.]+)$", text, flags=re.M))
            cols = st.columns(4)
            for col, name in zip(
                cols,
                ["Total Requests", "Satisfied Requests", "Unsatisfied Requests", "Number of Merges"],
            ):
                col.metric(name, report.get(name, "-"))

            # Final memory map from the [start,size] blocks.
            free_part = text.split("Allocated Memory Blocks:")[0]
            alloc_part = text.split("Allocated Memory Blocks:")[-1].split("Simulation Report")[0]
            blocks = []
            for start, size in re.findall(r"\[(\d+),(\d+)\]", free_part):
                blocks.append({"Start": int(start), "Size": int(size), "State": "free"})
            for start, size in re.findall(r"\[(\d+),(\d+)\]", alloc_part):
                blocks.append({"Start": int(start), "Size": int(size), "State": "allocated"})
            blocks.sort(key=lambda b: b["Start"])

            if blocks:
                st.write("Memory at the end of the simulation (0 to 1000):")
                bar = ""
                for b in blocks:
                    colour = "#3b82f6" if b["State"] == "allocated" else "#d1d5db"
                    bar += (
                        f'<div title="{b["State"]} {b["Start"]}-{b["Start"] + b["Size"]}" '
                        f'style="width:{b["Size"] / 10}%;background:{colour};'
                        f'border-right:1px solid #ffffff;height:36px;"></div>'
                    )
                st.markdown(
                    f'<div style="display:flex;width:100%;border:1px solid #9ca3af;">{bar}</div>',
                    unsafe_allow_html=True,
                )
                st.caption("Blue: allocated blocks. Grey: free blocks.")
                st.dataframe(pd.DataFrame(blocks), hide_index=True)

            if show_raw:
                st.write("Program output:")
                st.code(trim(text) or "(no output)", language="text")

    show_source([
        "Memory-Simulation/memorysim.h",
        "Memory-Simulation/memorysim.cpp",
        "Memory-Simulation/main.cpp",
    ])


# ------------------------------------------------------------------
# 4. Simpletron
# ------------------------------------------------------------------
# Sample programs to offer, with input words and dump pages that suit them.
# gcd.sml is left out: it branches back to its first READ and never halts.
SML_SAMPLES = {
    "add.sml": ("5\n7", 2, "Reads two words, adds them, writes the sum from address 109."),
    "minus.sml": ("10\n3", 2, "Reads two words, subtracts the second from the first, writes the result."),
    "minmax.sml": ("9\n4", 1, "Reads two numbers and writes the larger one from address 52."),
    "mod.sml": ("17\n5\n1", 1, "Reads three words and writes address 24."),
    "arraysum.sml": (
        "4\n8\n15\n16\n-5", 1,
        "Reads numbers into an array starting at address 45 using the index "
        "register, until a negative number (not -1) is entered, then writes the sum.",
    ),
}

ZERO_ROW = re.compile(r"^\s*\d+ (000000 ){10}$")

with tab_sml:
    st.subheader("Simpletron machine simulator")
    st.write(
        "`main.cpp` simulates a simple computer with 10,000 words of memory, "
        "an accumulator and an index register. It loads a Simpletron Machine "
        "Language (.sml) program, runs it, and dumps the registers and memory "
        "when it halts. Each word is a 2-digit operation code and a 4-digit "
        "address, for example `100008` = READ into address 8, "
        "`300009` = ADD address 9, `450000` = HALT."
    )

    sample = st.selectbox("SML program", list(SML_SAMPLES.keys()), key="sml_pick")
    default_words, default_pages, about = SML_SAMPLES[sample]
    st.caption(about)

    col_prog, col_in = st.columns(2)
    with col_prog:
        program_text = st.text_area(
            f"{sample} (you can edit it)",
            value=read_source(f"Simpletron/{sample}"),
            height=260,
            max_chars=6000,
            key=f"sml_prog_{sample}",
        )
    with col_in:
        words_text = st.text_area(
            "Input words, one per line (each answers one 'Enter a word' prompt)",
            value=default_words,
            height=150,
            max_chars=2000,
            key=f"sml_words_{sample}",
        )
        pages = st.number_input(
            "Memory pages to dump when it halts (100 words each)",
            min_value=1, max_value=10, value=default_pages, step=1,
            key=f"sml_pages_{sample}",
        )
        hide_zeros = st.checkbox("Hide memory rows that are all zero", value=True, key="sml_zero")

    if st.button("Run Simpletron", key="sml_run"):
        words = [w.strip() for w in words_text.splitlines() if w.strip()]
        build = get_build("simpletron", "simpletron", ("Simpletron/main.cpp",))
        if not build["ok"]:
            show_compile_error(build)
        else:
            # Keyboard input, as a person would type it:
            #   y, the file name, the input words, the page count for the dump,
            #   then n to quit (which halts once more) and 0 pages for that dump.
            # Typing -1 at a READ halts and dumps, so a page count follows it too.
            lines = ["y", "program.sml"]
            for w in words:
                lines.append(w)
                if w == "-1":
                    lines.append(str(pages))
            lines += [str(pages), "n", "0"]

            with tempfile.TemporaryDirectory() as work:
                Path(work, "program.sml").write_text(program_text)
                text, _, reason = run_program(
                    [build["path"]], cwd=work, stdin_text="\n".join(lines) + "\n"
                )
            show_stop_reason(reason)

            written = re.findall(r"Memory \[\d+\] = -?\d+", text)
            if written:
                st.success("Program wrote:  " + ",  ".join(written))
            else:
                st.info("The program did not write any value.")

            shown = text
            if hide_zeros:
                shown = "\n".join(
                    line for line in text.splitlines() if not ZERO_ROW.match(line)
                )
            st.write("Program output and memory dump:")
            st.code(trim(shown) or "(no output)", language="text")

            with st.expander("Keyboard input sent to the program"):
                st.code("\n".join(lines), language="text")

    show_source(["Simpletron/main.cpp"])


# ------------------------------------------------------------------
# 5. fork() and wait()
# ------------------------------------------------------------------
FORK_DEMOS = {
    "fork-shared-array.cpp": (
        "After `fork()` the parent and the child each have their own copy of "
        "the array. The child multiplies its copy by -i; the parent's copy "
        "is unchanged. The parent does not wait, so the two lines can come "
        "out in either order."
    ),
    "pipe-deadlock.cpp": (
        "The parent calls `wait()` and only continues after the child "
        "(which sleeps 2 seconds to simulate work) has finished."
    ),
}

with tab_fork:
    st.subheader("Process practice: fork() and wait()")
    st.write("Two short programs from the process practice exercises.")

    demo = st.radio("Program", list(FORK_DEMOS.keys()), key="fork_pick")
    st.write(FORK_DEMOS[demo])

    if st.button("Run program", key="fork_run"):
        build = get_build(
            "process", demo.replace(".cpp", ""), (f"Process-Practice/{demo}",)
        )
        if not build["ok"]:
            show_compile_error(build)
        else:
            with tempfile.TemporaryDirectory() as work:
                text, _, reason = run_program([build["path"]], cwd=work)
            show_stop_reason(reason)
            st.write("Program output:")
            st.code(trim(text) or "(no output)", language="text")

    show_source([f"Process-Practice/{demo}"])


# ------------------------------------------------------------------
# 6. Systems programs (read only)
# ------------------------------------------------------------------
READ_ONLY = {
    "Worker-Boss/boss.cpp": (
        "Boss process: splits a prime search from 1 to an upper bound into "
        "equal ranges and starts one worker per range with `fork()` and "
        "`execl()`, waiting for each to finish."
    ),
    "Worker-Boss/worker.cpp": (
        "Worker process: takes a lower and upper bound on the command line "
        "and prints the primes in that range."
    ),
    "RJE-Server/rje_server.cpp": (
        "Remote Job Entry server: reads a login and a job from a named pipe "
        "(FIFO), checks the password hash against the user file, then forks "
        "and runs the job with `execvp()`."
    ),
    "RJE-Server/rje_client.cpp": (
        "Remote Job Entry client: hashes the password with `crypt()` and sends "
        "the user name, the hash and the command to run to the server over "
        "the named pipe."
    ),
    "Named-Pipes/npserver.cpp": (
        "Named pipe server: creates a FIFO, reads a RANGE request from a client "
        "and writes a response back over the same FIFO."
    ),
    "Named-Pipes/npclient.cpp": (
        "Named pipe client: writes a request to the FIFO and reads the reply."
    ),
}

with tab_read:
    st.subheader("Systems programs (code to read, not run)")
    st.write(
        "These programs talk between separate processes over named pipes or "
        "start long-running servers, so they are shown here as source code "
        "only and are not run on this page."
    )
    chosen = st.selectbox("File", list(READ_ONLY.keys()), key="read_pick")
    st.write(READ_ONLY[chosen])
    st.code(read_source(chosen), language="cpp", line_numbers=True)
