"""
CS2010 C and C++ Programming - my lab programs, compiled and run live.

Each tab compiles one of my C++ programs from this course with g++ (the
source files are used exactly as they are in the repo), feeds it the input
you choose, and shows what the program prints.
"""

import re
import subprocess
import tempfile
from pathlib import Path

import streamlit as st


# ---------------------------------------------------------------------------
# PATHS
# ---------------------------------------------------------------------------

APP_DIR = Path(__file__).resolve().parent
COURSE_DIR = APP_DIR.parent          # CS2010-C-CPP-Programming
LABS = COURSE_DIR / "labs"
PRACTICE = COURSE_DIR / "practice"

# Every program shown in the app: a short key -> the .cpp files to compile
PROGRAMS = {
    "knights_tour": [LABS / "Knights-Tour" / "main.cpp",
                     LABS / "Knights-Tour" / "knights_tour.cpp"],
    "dictionary": [LABS / "Dictionary" / "main.cpp",
                   LABS / "Dictionary" / "dictionary.cpp"],
    "text_analysis": [LABS / "Lab7-Text-Analysis" / "main.cpp"],
    "game_of_life": [PRACTICE / "game-of-life" / "main.cpp",
                     PRACTICE / "game-of-life" / "gameoflife.cpp"],
    "functional_vectors": [LABS / "Lab5-Functional-Vectors" / "main.cpp"],
    "coins": [LABS / "Lab3" / "Lab3_1.cpp", LABS / "Lab3" / "coins.cpp"],
    "adjacency": [PRACTICE / "programs" / "adjacency-matrix.cpp"],
}

# Header files that belong to a program (shown with its source, not compiled)
HEADERS = {
    "dictionary": [LABS / "Dictionary" / "dictionary.h"],
}

RUN_TIMEOUT = 10  # seconds a program may run before it is stopped


# ---------------------------------------------------------------------------
# COMPILE AND RUN HELPERS
# ---------------------------------------------------------------------------

@st.cache_resource(show_spinner="Compiling C++ with g++ ...")
def compile_program(key):
    """Compile one program once per server and return (binary path, error text)."""
    build_dir = Path(tempfile.mkdtemp(prefix="cs2010_"))
    binary = build_dir / key
    command = ["g++", "-std=c++17", "-O2"]
    for source in PROGRAMS[key]:
        command.append(str(source))
    command += ["-o", str(binary)]

    try:
        result = subprocess.run(command, capture_output=True, text=True, timeout=120)
    except FileNotFoundError:
        return None, "g++ was not found on this server."
    except subprocess.TimeoutExpired:
        return None, "Compiling took too long."

    if result.returncode != 0:
        return None, result.stderr
    return str(binary), ""


def run_program(key, stdin_text="", work_dir=None):
    """Run a compiled program with the given standard input.

    Returns a dict with the program's output, errors and exit code.
    """
    binary, error = compile_program(key)
    if binary is None:
        return {"ok": False, "stdout": "", "stderr": "Compile error:\n" + error}

    try:
        result = subprocess.run(
            [binary],
            input=stdin_text.encode("utf-8"),
            capture_output=True,
            timeout=RUN_TIMEOUT,
            cwd=work_dir,
        )
    except subprocess.TimeoutExpired:
        return {"ok": False, "stdout": "",
                "stderr": f"The program ran longer than {RUN_TIMEOUT} seconds and was stopped."}

    # errors="replace" keeps the app working if a program prints a byte
    # that is not valid text
    return {
        "ok": result.returncode == 0,
        "stdout": result.stdout.decode("utf-8", errors="replace"),
        "stderr": result.stderr.decode("utf-8", errors="replace"),
        "code": result.returncode,
    }


def show_run_result(result):
    """Print a program's output (and any error) on the page."""
    st.markdown("**Program output**")
    st.code(result["stdout"] if result["stdout"] else "(no output)", language="text")
    if result["stderr"]:
        st.error(result["stderr"])


def show_sources(key):
    """An expander with every source file the tab compiles."""
    files = PROGRAMS[key] + HEADERS.get(key, [])
    with st.expander("View my C++ source"):
        for path in files:
            st.caption(str(path.relative_to(COURSE_DIR.parent)))
            st.code(path.read_text(encoding="utf-8", errors="replace"), language="cpp")


def read_text_file(path):
    """Read a sample data file from the repo (empty text if it is missing)."""
    try:
        return path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return ""


# ---------------------------------------------------------------------------
# DRAWING HELPERS (plain SVG)
# ---------------------------------------------------------------------------

def knight_board_svg(board):
    """Draw the Knight's Tour board: move numbers on each square and the path."""
    n = len(board)
    cell = max(28, min(56, 480 // n))
    size = n * cell
    parts = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{size}" height="{size}" '
             f'viewBox="0 0 {size} {size}" style="max-width:100%;height:auto">']

    # squares and move numbers
    for row in range(n):
        for col in range(n):
            colour = "#eeeed2" if (row + col) % 2 == 0 else "#769656"
            x = col * cell
            y = row * cell
            parts.append(f'<rect x="{x}" y="{y}" width="{cell}" height="{cell}" fill="{colour}"/>')
            step = board[row][col]
            label = "" if step < 0 else str(step)
            parts.append(f'<text x="{x + cell / 2}" y="{y + cell / 2 + 4}" font-size="{cell // 3}" '
                         f'text-anchor="middle" font-family="monospace" fill="#1b1b1b">{label}</text>')

    # the knight's path, joining square 0 -> 1 -> 2 ...
    visited = []
    for row in range(n):
        for col in range(n):
            if board[row][col] >= 0:
                visited.append((board[row][col], row, col))
    visited.sort()
    points = []
    for step, row, col in visited:
        points.append(f"{col * cell + cell / 2},{row * cell + cell / 2}")
    if len(points) > 1:
        parts.append(f'<polyline points="{" ".join(points)}" fill="none" stroke="#c0392b" '
                     f'stroke-width="2" stroke-opacity="0.7"/>')

    # mark the start and the last square
    if visited:
        first = visited[0]
        last = visited[-1]
        parts.append(f'<circle cx="{first[2] * cell + cell / 2}" cy="{first[1] * cell + cell / 2}" '
                     f'r="{cell / 6}" fill="#2e86de"/>')
        parts.append(f'<circle cx="{last[2] * cell + cell / 2}" cy="{last[1] * cell + cell / 2}" '
                     f'r="{cell / 6}" fill="#c0392b"/>')
    parts.append("</svg>")
    return "".join(parts)


def life_grid_svg(grid):
    """Draw one Game of Life generation (1 = live cell)."""
    rows = len(grid)
    cols = len(grid[0]) if rows else 0
    cell = 28
    parts = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{cols * cell}" height="{rows * cell}" '
             f'viewBox="0 0 {cols * cell} {rows * cell}" style="max-width:100%;height:auto">']
    for r in range(rows):
        for c in range(cols):
            fill = "#27ae60" if grid[r][c] else "#f4f4f4"
            parts.append(f'<rect x="{c * cell}" y="{r * cell}" width="{cell - 2}" height="{cell - 2}" '
                         f'rx="4" fill="{fill}"/>')
    parts.append("</svg>")
    return "".join(parts)


def graph_svg(matrix):
    """Draw the 3-vertex directed graph described by an adjacency matrix."""
    positions = [(160, 40), (60, 200), (260, 200)]
    parts = ['<svg xmlns="http://www.w3.org/2000/svg" width="320" height="250" viewBox="0 0 320 250">',
             '<defs><marker id="arrow" viewBox="0 0 10 10" refX="10" refY="5" markerWidth="7" '
             'markerHeight="7" orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z" '
             'fill="#2e86de"/></marker></defs>']
    radius = 22
    for i in range(3):
        for j in range(3):
            if matrix[i][j] != 1:
                continue
            x1, y1 = positions[i]
            x2, y2 = positions[j]
            if i == j:
                # an edge from a vertex to itself: a small loop above it
                parts.append(f'<circle cx="{x1}" cy="{y1 - radius - 10}" r="12" fill="none" '
                             f'stroke="#2e86de" stroke-width="2"/>')
                continue
            # shorten the line so it stops at the edge of each circle
            dx = x2 - x1
            dy = y2 - y1
            length = (dx * dx + dy * dy) ** 0.5
            sx = x1 + dx / length * radius
            sy = y1 + dy / length * radius
            ex = x2 - dx / length * radius
            ey = y2 - dy / length * radius
            parts.append(f'<line x1="{sx}" y1="{sy}" x2="{ex}" y2="{ey}" stroke="#2e86de" '
                         f'stroke-width="2" marker-end="url(#arrow)"/>')
    for i in range(3):
        x, y = positions[i]
        parts.append(f'<circle cx="{x}" cy="{y}" r="{radius}" fill="#eeeeee" stroke="#555" stroke-width="2"/>')
        parts.append(f'<text x="{x}" y="{y + 6}" font-size="18" text-anchor="middle" '
                     f'font-family="sans-serif" fill="#1b1b1b">{i}</text>')
    parts.append("</svg>")
    return "".join(parts)


# ---------------------------------------------------------------------------
# PAGE
# ---------------------------------------------------------------------------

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


st.set_page_config(page_title="C and C++ Programs", layout="wide")
st.title("CS2010 C and C++ Programming")
st.write("Programs I wrote for my C and C++ course at Northwestern Polytechnic. "
         "Each tab compiles my C++ source with g++ on the server, runs it with "
         "the input you give, and shows exactly what the program prints.")
show_compiler()

# Results are kept in session state so they stay on screen when a
# slider or other widget on the page is changed
if "results" not in st.session_state:
    st.session_state["results"] = {}
results = st.session_state["results"]

TAB_LABELS = {
    "knights-tour": "Knight's Tour",
    "dictionary": "Word Dictionary",
    "text-analysis": "Text Analysis",
    "game-of-life": "Game of Life",
    "vectors": "Functional Vectors",
    "coins": "Coin Change",
    "adjacency-matrix": "Adjacency Matrix",
}

# A link can open one program directly, e.g. ?program=game-of-life
requested = st.query_params.get("program", "")

# on_change="rerun" makes the tabs lazy: only the open tab's code runs.
tabs = st.tabs(
    list(TAB_LABELS.values()),
    default=TAB_LABELS.get(requested),
    key="program_tab",
    on_change="rerun",
)


# ---- 1. KNIGHT'S TOUR -------------------------------------------------------
with tabs[0]:
    if tabs[0].open:
        st.subheader("Knight's Tour (Warnsdorff's heuristic)")
        st.write("The knight must visit every square of an n x n board once. At each "
                 "step my program moves to the square that has the fewest onward moves. "
                 "Squares are numbered in the order they are visited (rows and columns start at 0).")

        col1, col2, col3 = st.columns(3)
        size = col1.number_input("Board size (n)", min_value=1, max_value=16, value=8, step=1, key="kt_size")
        start_row = col2.number_input("Starting row", min_value=0, max_value=15, value=0, step=1, key="kt_row")
        start_col = col3.number_input("Starting column", min_value=0, max_value=15, value=0, step=1, key="kt_col")

        if st.button("Run Knight's Tour", key="kt_run"):
            if start_row >= size or start_col >= size:
                st.warning("The starting square must be inside the board.")
            else:
                # same answers a person would type: size, row, column, then "n" for no more boards
                stdin_text = f"{int(size)}\n{int(start_row)}\n{int(start_col)}\nn\n"
                results["knights_tour"] = {"run": run_program("knights_tour", stdin_text), "n": int(size)}

        if "knights_tour" in results:
            saved = results["knights_tour"]
            run = saved["run"]
            n = saved["n"]

            # read the n rows of numbers printed after "Knight's Tour solution:"
            board = []
            after_title = run["stdout"].split("Knight's Tour solution:")
            if len(after_title) > 1:
                for line in after_title[1].strip().splitlines():
                    numbers = re.findall(r"-?\d+", line)
                    if len(numbers) == n:
                        board.append([int(value) for value in numbers])
                    if len(board) == n:
                        break

            if len(board) == n:
                visited = 0
                for row in board:
                    for value in row:
                        if value >= 0:
                            visited += 1
                if visited == n * n:
                    st.success(f"Complete tour: all {n * n} squares visited.")
                else:
                    st.info(f"The heuristic got stuck after visiting {visited} of {n * n} squares "
                            "(blank squares were not reached). Try another start or board size.")
                left, right = st.columns([3, 2])
                with left:
                    st.html(knight_board_svg(board))
                    st.caption("Blue dot: start. Red dot: last square. The red line follows the knight.")
                with right:
                    show_run_result(run)
            else:
                show_run_result(run)

        show_sources("knights_tour")


# ---- 2. WORD DICTIONARY -----------------------------------------------------
with tabs[1]:
    if tabs[1].open:
        st.subheader("Word-frequency dictionary with histograms")
        st.write("Reads text, lowercases it, ignores punctuation, counts each word, and prints "
                 "horizontal and vertical histograms. It then sorts the list alphabetically "
                 "and by frequency using function pointers.")

        default_dictionary_text = read_text_file(LABS / "Dictionary" / "data.dat")
        dictionary_text = st.text_area("Text to analyse (starts with my sample data.dat)",
                                       value=default_dictionary_text, height=160, max_chars=5000,
                                       key="dict_text")

        if st.button("Build dictionary", key="dict_run"):
            # the program reads standard input until end of file
            results["dictionary"] = run_program("dictionary", dictionary_text)

        if "dictionary" in results:
            run = results["dictionary"]
            # collect "word : count" lines for a chart
            counts = {}
            for line in run["stdout"].splitlines():
                match = re.fullmatch(r"([a-z]+) : (\d+)", line.strip())
                if match:
                    counts[match.group(1)] = int(match.group(2))
            if counts:
                st.markdown("**Word counts read from the program's output**")
                chart_data = {"word": list(counts.keys()), "count": list(counts.values())}
                st.bar_chart(chart_data, x="word", y="count", horizontal=True)
            show_run_result(run)

        show_sources("dictionary")


# ---- 3. TEXT ANALYSIS -------------------------------------------------------
with tabs[2]:
    if tabs[2].open:
        st.subheader("Text analysis with STL containers (Lab 7)")
        st.write("Counts letters, words and lines, prints letter frequencies, the set of unique "
                 "words, word frequencies and a histogram. It uses set, map, tuple and "
                 "priority_queue. The program reads a file called data.txt, so your text is "
                 "saved as data.txt in a temporary folder before it runs.")

        default_analysis_text = read_text_file(LABS / "Lab7-Text-Analysis" / "data.txt")
        analysis_text = st.text_area("Contents of data.txt (starts with my sample file)",
                                     value=default_analysis_text, height=160, max_chars=5000,
                                     key="lab7_text")

        if st.button("Analyse text", key="lab7_run"):
            with tempfile.TemporaryDirectory() as folder:
                (Path(folder) / "data.txt").write_text(analysis_text, encoding="utf-8")
                results["text_analysis"] = run_program("text_analysis", "", work_dir=folder)

        if "text_analysis" in results:
            run = results["text_analysis"]
            letters = re.search(r"Number of Letters: (\d+)", run["stdout"])
            words = re.search(r"Number of Words: (\d+)", run["stdout"])
            lines = re.search(r"Number of Lines: (\d+)", run["stdout"])
            if letters and words and lines:
                m1, m2, m3 = st.columns(3)
                m1.metric("Letters", letters.group(1))
                m2.metric("Words", words.group(1))
                m3.metric("Lines", lines.group(1))
            show_run_result(run)

        show_sources("text_analysis")


# ---- 4. GAME OF LIFE --------------------------------------------------------
with tabs[3]:
    if tabs[3].open:
        st.subheader("Conway's Game of Life (10 x 10 grid)")
        st.write("My program reads the live cells as row and column pairs, then prints one "
                 "generation each time a key is entered. The app sends the cells, then one "
                 "key per generation, then q to quit.")

        patterns = {
            "Glider": "1 2\n2 3\n3 1\n3 2\n3 3",
            "Blinker": "4 3\n4 4\n4 5",
            "Toad": "4 4\n4 5\n4 6\n5 3\n5 4\n5 5",
            "Beacon": "2 2\n2 3\n3 2\n4 5\n5 4\n5 5",
        }
        pattern = st.selectbox("Starting pattern", list(patterns.keys()), key="gol_pattern")
        cells_text = st.text_area("Live cells, one 'row column' pair per line (0 to 9)",
                                  value=patterns[pattern], height=140, key="gol_cells_" + pattern)
        generations = st.slider("Generations to show", min_value=1, max_value=30, value=12, key="gol_gens")

        if st.button("Run Game of Life", key="gol_run"):
            # check the input first, so the program only ever gets numbers
            cell_lines = []
            problem = ""
            for line in cells_text.splitlines():
                parts = line.split()
                if not parts:
                    continue
                if (len(parts) != 2 or not parts[0].isdigit() or not parts[1].isdigit()
                        or len(parts[0]) > 2 or len(parts[1]) > 2):
                    problem = f"'{line}' is not a 'row column' pair of numbers from 0 to 9."
                    break
                cell_lines.append(f"{parts[0]} {parts[1]}")
            if problem:
                st.warning(problem)
            else:
                stdin_text = "\n".join(cell_lines) + "\n-1 -1\n"
                stdin_text += "n\n" * (generations - 1) + "q\n"
                results["game_of_life"] = run_program("game_of_life", stdin_text)

        if "game_of_life" in results:
            run = results["game_of_life"]
            # each generation is 10 lines made of "O" (live) and "." (dead)
            grids = []
            current = []
            for line in run["stdout"].splitlines():
                if "Press any key" in line:
                    line = line.split(":", 1)[1]
                tokens = line.split()
                if len(tokens) == 10 and all(token in ("O", ".") for token in tokens):
                    current.append([1 if token == "O" else 0 for token in tokens])
                    if len(current) == 10:
                        grids.append(current)
                        current = []
            if grids:
                if len(grids) > 1:
                    shown = st.slider("Generation", min_value=1, max_value=len(grids), value=1, key="gol_shown")
                else:
                    shown = 1
                st.html(life_grid_svg(grids[shown - 1]))
                st.caption(f"Generation {shown} of {len(grids)}")
            with st.expander("Raw program output"):
                show_run_result(run)

        show_sources("game_of_life")


# ---- 5. FUNCTIONAL VECTORS --------------------------------------------------
with tabs[4]:
    if tabs[4].open:
        st.subheader("Functional programming on vectors with templates (Lab 5)")
        st.write("Templates for map, filter, reduce, zip and generate over nested vectors, "
                 "used on int, string and char vectors. The program has no input; its values "
                 "are set in main().")
        st.markdown(
            "- `zip(v, w)` interleaves two vectors\n"
            "- `generate(10, f)` builds the squares 0 to 81\n"
            "- `filter(w, g)` keeps values above 0\n"
            "- `map(w, h)` turns each value into 1 or 0\n"
            "- `reduce(...)` adds everything into one value (for strings, joins them)"
        )

        if st.button("Run functional vectors", key="lab5_run"):
            results["functional_vectors"] = run_program("functional_vectors", "")

        if "functional_vectors" in results:
            show_run_result(results["functional_vectors"])
            st.caption("The last reduce adds char codes together, so it overflows a char and prints "
                       "an unreadable character. My lab README lists this and the bracket printing "
                       "as known limitations.")

        show_sources("functional_vectors")


# ---- 6. COIN CHANGE ---------------------------------------------------------
with tabs[5]:
    if tabs[5].open:
        st.subheader("Coin change from a dollar (Lab 3)")
        st.write("Enter a purchase under one dollar. The program works out the change from 100 "
                 "cents using the fewest quarters, dimes, nickels and pennies. The coin values "
                 "are global variables in a second file (coins.cpp) shared through extern.")

        purchase = st.number_input("Purchase amount in cents", min_value=0, max_value=99, value=37,
                                   step=1, key="coins_amount")

        if st.button("Make change", key="coins_run"):
            results["coins"] = run_program("coins", f"{int(purchase)}\n")

        if "coins" in results:
            run = results["coins"]
            coin_counts = {}
            for name in ["Quarters", "Dimes", "Nickels", "Pennies"]:
                match = re.search(name + r": (\d+)", run["stdout"])
                if match:
                    coin_counts[name] = int(match.group(1))
            if len(coin_counts) == 4:
                columns = st.columns(4)
                index = 0
                for name, count in coin_counts.items():
                    columns[index].metric(name, count)
                    index += 1
            show_run_result(run)

        show_sources("coins")


# ---- 7. ADJACENCY MATRIX ----------------------------------------------------
with tabs[6]:
    if tabs[6].open:
        st.subheader("Directed graph as an adjacency matrix")
        st.write("A graph with 3 vertices (0, 1, 2). Enter the edges and my program fills a "
                 "3 x 3 matrix, putting 1 where there is an edge from one vertex to another.")

        edges_text = st.text_area("Edges, one 'from to' pair per line (vertices 0 to 2)",
                                  value="0 1\n1 2\n2 0", height=120, key="adj_edges")

        if st.button("Build matrix", key="adj_run"):
            # check the edges first: the program trusts its input
            edge_lines = []
            problem = ""
            for line in edges_text.splitlines():
                parts = line.split()
                if not parts:
                    continue
                if len(parts) != 2 or parts[0] not in ("0", "1", "2") or parts[1] not in ("0", "1", "2"):
                    problem = f"'{line}' is not a pair of vertices between 0 and 2."
                    break
                edge_lines.append(f"{parts[0]} {parts[1]}")
            if problem:
                st.warning(problem)
            elif len(edge_lines) > 9:
                st.warning("A 3-vertex graph has at most 9 edges.")
            else:
                stdin_text = f"{len(edge_lines)}\n" + "\n".join(edge_lines) + "\n"
                results["adjacency"] = run_program("adjacency", stdin_text)

        if "adjacency" in results:
            run = results["adjacency"]
            matrix = []
            after_title = run["stdout"].split("Adjacency Matrix:")
            if len(after_title) > 1:
                for line in after_title[1].strip().splitlines():
                    numbers = line.split()
                    if len(numbers) == 3:
                        matrix.append([int(value) for value in numbers])
            if len(matrix) == 3:
                left, right = st.columns(2)
                with left:
                    table = {}
                    for col in range(3):
                        table[f"to {col}"] = [matrix[row][col] for row in range(3)]
                    st.markdown("**Matrix (rows are 'from')**")
                    st.table(table)
                with right:
                    st.html(graph_svg(matrix))
            show_run_result(run)

        show_sources("adjacency")
