"""
First-year Java labs, running live.

Each tab compiles one of my original Java programs with javac and runs it
with java. The Java source files are read from the course folder and are
never changed. Python only prepares the input (typed lines and data files)
and shows the program's output.
"""

import glob
import os
import platform
import re
import shutil
import subprocess
import tempfile
import time
from pathlib import Path

import altair as alt
import pandas as pd
import streamlit as st

# The course folder (Java-First-Year), one level above this app folder.
COURSE_DIR = Path(__file__).resolve().parent.parent

# Longest time one program run may take, in seconds.
TIME_LIMIT = 15

# Each program: its source file (relative to the course folder) and the
# class name that java runs (package name included when the file has one).
PROGRAMS = {
    "simpletron": {
        "source": "practice/SimpletronV2/other-versions/SimpletronV2.java",
        "main": "SimpletronV2",
    },
    "walk": {
        "source": "labs/Lab9_1/other-versions/DrunkardsWalk.java",
        "main": "DrunkardsWalk",
    },
    "bean": {
        "source": "more-programs/LabTask1.java",
        "main": "labtask1.LabTask1",
    },
    "quiz": {
        "source": "labs/Lab9_2/src/lab9_2/Lab9_3.java",
        "main": "lab9_2.Lab9_3",
    },
    "paystub": {
        "source": "labs/Lab6_3/src/lab6_3/Lab6_3.java",
        "main": "Lab6_3.Lab6_3",
    },
    "secret": {
        "source": "labs/Lab4_5/src/lab4_5/Lab4_5.java",
        "main": "Lab4_5.Lab4_5",
    },
}


# ---------------------------------------------------------------------------
# Helpers: read files, compile, run
# ---------------------------------------------------------------------------

def read_course_file(relative_path):
    """Return the text of a file in the course folder."""
    return (COURSE_DIR / relative_path).read_text(encoding="utf-8", errors="replace")


def java_env():
    """Environment for javac and java, without JVM option variables that
    would print an extra 'Picked up ...' line."""
    env = dict(os.environ)
    env.pop("JAVA_TOOL_OPTIONS", None)
    env.pop("_JAVA_OPTIONS", None)
    return env


def clean_errors(text):
    """Drop the JVM's 'Picked up ...' notice lines from error output."""
    lines = [line for line in text.splitlines() if not line.startswith("Picked up ")]
    return "\n".join(lines).strip()


@st.cache_resource(show_spinner="Setting up Java on this server (first visit only, this can take a minute)...")
def find_java():
    """Find javac and java, in this order:

    1. on the PATH (the JDK from packages.txt, when it installed cleanly);
    2. in /usr/lib/jvm, where apt unpacks the JDK even when it could not
       finish setting up the javac and java commands;
    3. a JDK downloaded once from Adoptium (Eclipse Temurin) into the home
       folder, with the install-jdk package.

    Returns a dict with 'javac', 'java' and 'how', or 'error' when no JDK
    could be found or set up.
    """
    javac, java = shutil.which("javac"), shutil.which("java")
    if javac and java:
        return {"javac": javac, "java": java, "how": "JDK on the PATH"}

    for candidate in sorted(glob.glob("/usr/lib/jvm/*/bin/javac"), reverse=True):
        bin_dir = Path(candidate).parent
        if (bin_dir / "java").exists():
            return {"javac": str(bin_dir / "javac"), "java": str(bin_dir / "java"),
                    "how": f"JDK in {bin_dir.parent}"}

    home = Path.home() / ".jdk"
    for candidate in sorted(home.glob("*/bin/javac"), reverse=True):
        bin_dir = candidate.parent
        return {"javac": str(bin_dir / "javac"), "java": str(bin_dir / "java"),
                "how": f"downloaded JDK in {bin_dir.parent}"}

    try:
        import jdk  # the install-jdk package
        from jdk.enums import Architecture
        if platform.machine().lower() in ("aarch64", "arm64"):
            arch = Architecture.AARCH64
        else:
            arch = Architecture.X64
        java_home = Path(jdk.install("17", arch=arch, path=str(home)))
    except Exception as error:  # no network, no space, unknown platform
        return {"error": f"Could not download a JDK: {error}"}
    bin_dir = java_home / "bin"
    if (bin_dir / "javac").exists() and (bin_dir / "java").exists():
        return {"javac": str(bin_dir / "javac"), "java": str(bin_dir / "java"),
                "how": f"downloaded JDK in {java_home}"}
    return {"error": f"The downloaded JDK in {java_home} has no javac."}


@st.cache_resource(show_spinner="Compiling Java...")
def compile_program(key):
    """Compile one program with javac into its own folder.

    Returns a dict with 'classes' (the folder) or 'error' (compiler output).
    The result is cached, so each program is compiled once per server.
    """
    source = COURSE_DIR / PROGRAMS[key]["source"]
    classes_dir = tempfile.mkdtemp(prefix=f"java_{key}_")
    result = subprocess.run(
        [find_java()["javac"], "-d", classes_dir, str(source)],
        capture_output=True,
        text=True,
        timeout=60,
        env=java_env(),
    )
    if result.returncode != 0:
        return {"classes": None, "error": clean_errors(result.stderr)}
    return {"classes": classes_dir, "error": ""}


def run_java(key, input_lines=(), data_files=None):
    """Run one compiled program and return its console transcript.

    input_lines are typed one at a time, each after the program prints a
    new prompt. Some programs open a new Scanner for every read, so sending
    all the input at once would leave the later Scanners with nothing.

    data_files maps a file name to its text; each file is written into a
    fresh working folder that the program runs in.
    """
    compiled = compile_program(key)
    if compiled["classes"] is None:
        return {"output": "", "errors": compiled["error"], "ok": False, "timed_out": False}

    with tempfile.TemporaryDirectory() as work_dir:
        work = Path(work_dir)
        for name, text in (data_files or {}).items():
            (work / name).write_text(text, encoding="utf-8")

        out_path = work / "stdout.txt"
        err_path = work / "stderr.txt"
        typed = []  # (byte offset in the output, text typed there)
        timed_out = False

        with open(out_path, "wb") as out_file, open(err_path, "wb") as err_file:
            process = subprocess.Popen(
                [find_java()["java"], "-cp", compiled["classes"], PROGRAMS[key]["main"]],
                cwd=work,
                stdin=subprocess.PIPE,
                stdout=out_file,
                stderr=err_file,
                env=java_env(),
            )
            deadline = time.time() + TIME_LIMIT
            seen = 0

            for line in input_lines:
                # Wait until the program prints something new (its prompt).
                while (process.poll() is None and time.time() < deadline
                       and out_path.stat().st_size == seen):
                    time.sleep(0.02)
                if process.poll() is not None or time.time() >= deadline:
                    break
                time.sleep(0.05)  # let the prompt finish printing
                seen = out_path.stat().st_size
                typed.append((seen, line))
                try:
                    process.stdin.write((line + "\n").encode("utf-8"))
                    process.stdin.flush()
                except OSError:
                    break

            try:
                process.stdin.close()
            except OSError:
                pass

            try:
                process.wait(timeout=max(1, deadline - time.time()))
            except subprocess.TimeoutExpired:
                process.kill()
                process.wait()
                timed_out = True

        raw = out_path.read_bytes()
        errors = clean_errors(err_path.read_text(encoding="utf-8", errors="replace"))

    # Put what was typed back into the output, the way a console shows it.
    transcript = b""
    start = 0
    for offset, line in typed:
        transcript += raw[start:offset] + line.encode("utf-8") + b"\n"
        start = offset
    transcript += raw[start:]

    return {
        "output": transcript.decode("utf-8", errors="replace"),
        "errors": errors,
        "ok": process.returncode == 0 and not timed_out,
        "timed_out": timed_out,
    }


def show_problems(result):
    """Show a compile error, a run-time error or a time-out, if any."""
    if result["timed_out"]:
        st.warning(f"The program was stopped after {TIME_LIMIT} seconds.")
    if result["errors"]:
        st.error("The program reported an error:")
        st.code(result["errors"], language="text")


def show_source(key):
    """An expander with the program's original Java source."""
    path = PROGRAMS[key]["source"]
    with st.expander(f"Java source: {path}"):
        st.code(read_course_file(path), language="java")


def run_when_asked(state_key, pressed, run):
    """Run on the first visit and whenever the Run button is pressed.
    The last result is kept in session state so it stays visible when
    another tab's button is pressed."""
    if pressed or state_key not in st.session_state:
        with st.spinner("Running..."):
            st.session_state[state_key] = run()
    return st.session_state[state_key]


# ---------------------------------------------------------------------------
# Page
# ---------------------------------------------------------------------------

st.set_page_config(page_title="First-Year Java Labs", layout="wide")
st.title("First-Year Java Labs")
st.write(
    "Programs from my first-year Java labs. Each tab compiles the original "
    "source with `javac` and runs it with `java`; change the input and run it again."
)

java_tools = find_java()
if "error" in java_tools:
    st.error("This server has no Java Development Kit, so the programs can't run here "
             "right now. The Java source of each program is shown below.")
    st.caption(java_tools["error"])
    find_java.clear()  # try again on the next visit instead of keeping the failure
    for program_key in PROGRAMS:
        show_source(program_key)
    st.stop()

TAB_LABELS = {
    "simpletron": "Simpletron simulator",
    "walk": "Drunkard's walk",
    "bean": "Bean machine",
    "quiz": "Quiz grader",
    "paystub": "Paystub",
    "secret": "Secret message",
}

# A link can open one program directly, e.g. ?program=paystub
requested = st.query_params.get("program", "")
st.caption("Pick a program. Only the open tab compiles and runs, so the first run of each "
           "one takes a few seconds.")

# on_change="rerun" makes the tabs lazy: only the open tab's code runs.
tab_simpletron, tab_walk, tab_bean, tab_quiz, tab_paystub, tab_secret = st.tabs(
    list(TAB_LABELS.values()),
    default=TAB_LABELS.get(requested),
    key="program_tab",
    on_change="rerun",
)


# 1. SIMPLETRON -------------------------------------------------------------

SIMPLETRON_PRESETS = {
    "Add two numbers you type": {
        "program": "100007\n100008\n200007\n300008\n250009\n110009\n450000",
        "numbers": "12\n30",
    },
    "Add three constants": {
        "program": "210015\n250020\n210027\n300020\n250020\n210100\n300020\n250020\n110020\n450000",
        "numbers": "",
    },
}

with tab_simpletron:
    if tab_simpletron.open:
        st.subheader("Simpletron V2: a machine-language simulator")
        st.write(
            "A small virtual computer with 10,000 words of memory, an accumulator and an "
            "instruction counter. It loads a program in Simpletron Machine Language (SML) "
            "from a file, then runs the fetch, decode and execute loop and prints a core "
            "dump when it halts."
        )
        st.markdown(
            "Each word is six digits: a two-digit operation code and a four-digit operand. "
            "Codes: `10` READ, `11` WRITE, `20` LOAD, `21` LOAD immediate, `25` STORE, "
            "`30` ADD, `45` HALT."
        )

        preset = st.selectbox("Example program", list(SIMPLETRON_PRESETS), key="sml_preset")
        left, right = st.columns([2, 1])
        with left:
            program_text = st.text_area(
                "SML program (one word per line; saved as program.sml)",
                value=SIMPLETRON_PRESETS[preset]["program"],
                height=220,
                key=f"sml_program_{preset}",
            )
        with right:
            numbers_text = st.text_area(
                "Numbers typed at each READ (one per line)",
                value=SIMPLETRON_PRESETS[preset]["numbers"],
                height=220,
                key=f"sml_numbers_{preset}",
            )

        # Blank lines would not parse as numbers, so they are left out of the file.
        program_lines = [line.strip() for line in program_text.splitlines() if line.strip()]
        typed_numbers = [line.strip() for line in numbers_text.splitlines() if line.strip()]

        pressed = st.button("Run Simpletron", key="run_simpletron", type="primary")
        result = run_when_asked(
            "result_simpletron",
            pressed,
            lambda: run_java(
                "simpletron",
                # The program asks whether to load from a file, then for its name.
                input_lines=["Y", "program.sml"] + typed_numbers,
                data_files={"program.sml": "\n".join(program_lines) + "\n"},
            ),
        )

        # Split the run into the program's own output and the core dump.
        run_part, _, dump_part = result["output"].partition("*** Core Dump ***")
        st.markdown("**Console**")
        st.code(run_part.strip() or "(no output)", language="text")
        show_problems(result)

        if dump_part:
            registers, _, memory = dump_part.partition("MEMORY:")
            page_zero = "\n".join(memory.strip().splitlines()[:10])
            col_regs, col_mem = st.columns([1, 2])
            with col_regs:
                st.markdown("**Registers at halt**")
                st.code(registers.strip(), language="text")
            with col_mem:
                st.markdown("**Memory, first 100 words**")
                st.code(page_zero, language="text")
            with st.expander("Full core dump (all 10,000 words)"):
                st.code("*** Core Dump ***" + dump_part, language="text")

        show_source("simpletron")


# 2. DRUNKARD'S WALK --------------------------------------------------------

with tab_walk:
    if tab_walk.open:
        st.subheader("Drunkard's walk: a random-walk simulation")
        st.write(
            "Starting at a lamp post at (0, 0), each step goes north, east, south or west "
            "at random. The program prints every step and the straight-line distance "
            "back to the lamp post."
        )
        steps = st.number_input("Number of steps", min_value=1, max_value=2000, value=40, step=1, key="walk_steps")
        pressed = st.button("Run the walk", key="run_walk", type="primary")
        result = run_when_asked(
            "result_walk", pressed, lambda: run_java("walk", input_lines=[str(steps)])
        )

        # Read each "step  direction  (x, y)" line from the output.
        rows = []
        for match in re.finditer(r"^(\d+)\t(\w+)\t\t\((-?\d+), (-?\d+)\)", result["output"], re.MULTILINE):
            rows.append({
                "step": int(match.group(1)),
                "direction": match.group(2),
                "x": int(match.group(3)),
                "y": int(match.group(4)),
            })
        distance = re.search(r"Distance to lamp post = ([\d.]+)", result["output"])

        if rows:
            path = pd.DataFrame([{"step": 0, "direction": "START", "x": 0, "y": 0}] + rows)
            col_chart, col_stats = st.columns([3, 1])
            with col_stats:
                st.metric("Steps", len(rows))
                st.metric("Ends at", f"({rows[-1]['x']}, {rows[-1]['y']})")
                if distance:
                    st.metric("Distance to lamp post", distance.group(1))
            with col_chart:
                line = alt.Chart(path).mark_line(point=True).encode(
                    x=alt.X("x:Q", title="x (east)"),
                    y=alt.Y("y:Q", title="y (north)"),
                    order="step:Q",
                    tooltip=["step", "direction", "x", "y"],
                )
                lamp = alt.Chart(pd.DataFrame({"x": [0], "y": [0]})).mark_point(
                    shape="diamond", size=200, filled=True, color="orange"
                ).encode(x="x:Q", y="y:Q")
                st.altair_chart(line + lamp)

        with st.expander("Console", expanded=steps <= 60):
            st.code(result["output"], language="text")
        show_problems(result)
        show_source("walk")


# 3. BEAN MACHINE -----------------------------------------------------------

with tab_bean:
    if tab_bean.open:
        st.subheader("Bean machine (Galton box)")
        st.write(
            "Balls drop through rows of pegs and bounce left (L) or right (R) at each one. "
            "The number of right bounces decides the slot a ball lands in. The program "
            "prints each ball's path, then a histogram of the slots, which takes the shape "
            "of a bell curve as more balls drop."
        )
        col_balls, col_slots = st.columns(2)
        with col_balls:
            balls = st.number_input("Balls to drop", min_value=1, max_value=1000, value=200, step=10, key="bean_balls")
        with col_slots:
            slots = st.number_input("Slots", min_value=2, max_value=20, value=8, step=1, key="bean_slots")
        pressed = st.button("Drop the balls", key="run_bean", type="primary")
        result = run_when_asked(
            "result_bean", pressed, lambda: run_java("bean", input_lines=[str(balls), str(slots)])
        )

        # Path lines hold only L and R (the first one follows the two prompts).
        # Everything after the last path line is the program's histogram.
        lines = result["output"].splitlines()
        last_path = -1
        for index, text in enumerate(lines):
            if re.search(r"(^|\s)[LR]+$", text):
                last_path = index
        histogram_rows = lines[last_path + 1:] if last_path >= 0 else []

        if histogram_rows:
            width = max(len(row) for row in histogram_rows)
            counts = [sum(1 for row in histogram_rows if i < len(row) and row[i] == "0") for i in range(width)]
            chart_data = pd.DataFrame({"slot": [str(i) for i in range(width)], "balls": counts})
            col_chart, col_hist = st.columns([3, 2])
            with col_chart:
                st.markdown("**Balls per slot (read from the program's histogram)**")
                st.bar_chart(chart_data, x="slot", y="balls")
            with col_hist:
                st.markdown("**The program's histogram**")
                st.code("\n".join(histogram_rows), language="text")

        with st.expander("Console (every ball's path)"):
            st.code(result["output"], language="text")
        show_problems(result)
        show_source("bean")


# 4. QUIZ GRADER ------------------------------------------------------------

with tab_quiz:
    if tab_quiz.open:
        st.subheader("Quiz grader: file input and string comparison")
        st.write(
            "Reads QuizData.txt: the course title, the number of students, the answer key, "
            "then one line per student with their answers and name. It compares each answer "
            "with the key letter by letter and prints each score and the class average."
        )
        quiz_data = st.text_area(
            "QuizData.txt",
            value=read_course_file("labs/Lab9_2/QuizData.txt"),
            height=300,
            key="quiz_data",
        )
        pressed = st.button("Grade the quiz", key="run_quiz", type="primary")
        result = run_when_asked(
            "result_quiz", pressed, lambda: run_java("quiz", data_files={"QuizData.txt": quiz_data})
        )

        scores = []
        for match in re.finditer(r"^(\d+)\s+:\s+(.+?)\s*$", result["output"], re.MULTILINE):
            scores.append({"student": match.group(2), "correct": int(match.group(1))})
        average = re.search(r"Class Average = ([\d.]+)", result["output"])

        col_out, col_chart = st.columns(2)
        with col_out:
            st.markdown("**Console**")
            st.code(result["output"], language="text")
        with col_chart:
            if average:
                st.metric("Class average", average.group(1))
            if scores:
                st.bar_chart(pd.DataFrame(scores), x="student", y="correct", horizontal=True)
        show_problems(result)
        show_source("quiz")


# 5. PAYSTUB ----------------------------------------------------------------

def read_paycheck_defaults():
    """Starting values for the form, taken from PaycheckData3.txt."""
    words = read_course_file("labs/Lab6_3/PaycheckData3.txt").split()
    return {
        "first": words[0],
        "last": words[1],
        "number": int(words[2]),
        "wage": float(words[3]),
        "hours": [float(word) for word in words[4:11]],
    }


DAYS = ["Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"]

with tab_paystub:
    if tab_paystub.open:
        st.subheader("Employee paystub with overtime")
        st.write(
            "Reads an employee's name, number, hourly wage and seven days of hours from "
            "PaycheckData3.txt. Hours past 8 in a day are overtime: time and a half on "
            "weekdays, double time on weekends."
        )
        defaults = read_paycheck_defaults()
        col_a, col_b, col_c, col_d = st.columns(4)
        with col_a:
            first_name = st.text_input("First name", value=defaults["first"], key="pay_first")
        with col_b:
            last_name = st.text_input("Last name", value=defaults["last"], key="pay_last")
        with col_c:
            employee_number = st.number_input("Employee number", min_value=0, value=defaults["number"], step=1, key="pay_number")
        with col_d:
            wage = st.number_input("Hourly wage ($)", min_value=0.0, value=defaults["wage"], step=0.25, format="%.2f", key="pay_wage")

        hours = []
        for column, day, default_hours in zip(st.columns(7), DAYS, defaults["hours"]):
            with column:
                hours.append(st.number_input(day, min_value=0.0, max_value=24.0, value=default_hours,
                                             step=0.5, format="%.1f", key=f"pay_{day}"))

        # The program reads single words for the names, so spaces are removed.
        first_word = "".join(first_name.split()) or "First"
        last_word = "".join(last_name.split()) or "Last"
        paycheck_file = (
            f"{first_word} {last_word}  {int(employee_number)}\n{wage:.2f}\n"
            + "\n".join(f"{h:g}" for h in hours) + "\n"
        )

        pressed = st.button("Make the paystub", key="run_paystub", type="primary")
        result = run_when_asked(
            "result_paystub", pressed,
            lambda: run_java("paystub", data_files={"PaycheckData3.txt": paycheck_file}),
        )

        col_out, col_file = st.columns([2, 1])
        with col_out:
            total = re.search(r"Total Salary\s*:\$\s*([\d.]+)", result["output"])
            if total:
                st.metric("Total salary", f"${total.group(1)}")
            st.markdown("**Console**")
            st.code(result["output"], language="text")
        with col_file:
            st.markdown("**PaycheckData3.txt used for this run**")
            st.code(paycheck_file, language="text")
        show_problems(result)
        show_source("paystub")


# 6. SECRET MESSAGE ---------------------------------------------------------

with tab_secret:
    if tab_secret.open:
        st.subheader("Secret message decoder: string processing")
        st.write(
            "SecretMsg.txt looks like seven ordinary sentences. The program skips to set "
            "words, takes first letters, substrings and word lengths, and joins them into "
            "a hidden note."
        )
        secret_text = st.text_area(
            "SecretMsg.txt",
            value=read_course_file("labs/Lab4_5/SecretMsg.txt"),
            height=220,
            key="secret_text",
        )
        pressed = st.button("Decode", key="run_secret", type="primary")
        result = run_when_asked(
            "result_secret", pressed, lambda: run_java("secret", data_files={"SecretMsg.txt": secret_text})
        )
        if result["ok"] and result["output"].strip():
            st.success(f"Hidden message: {result['output'].strip()}")
        st.markdown("**Console**")
        st.code(result["output"] or "(no output)", language="text")
        show_problems(result)
        show_source("secret")
