# CS3790 Operating Systems labs app

A Streamlit app that compiles my CS3790 C++ lab programs with g++ and runs them in the browser. The C++ source files in the course folder are compiled as they are; the app only supplies the input and shows the output.

## Tabs

- **Round-robin scheduler**: compiles `Round-Robin-Scheduler/scheduler.cpp` and `period.cpp`, runs the scheduler for a few seconds and charts which child process (A, B or C) was printing over time.
- **Banker's algorithm**: compiles `Bankers/bankers.cpp`. The contents of `input.txt` and the list of resource requests can be edited; the table shows whether each request was granted, denied as unsafe, or rejected.
- **Memory allocation**: compiles `Memory-Simulation/main.cpp` and `memorysim.cpp`, runs the simulation and draws the final memory map with the report numbers.
- **Simpletron**: compiles `Simpletron/main.cpp` and runs one of the `.sml` programs (add, minus, minmax, mod, arraysum) with the input words chosen, showing the output and the memory dump. The program text can be edited before running.
- **fork() and wait()**: compiles and runs `Process-Practice/fork-shared-array.cpp` and `Process-Practice/pipe-deadlock.cpp`.
- **Systems programs (read only)**: shows the source of the Worker-Boss, RJE-Server and Named-Pipes programs. These use named pipes between separate processes or long-running servers, so they are not run.

## Run locally

Needs Python 3 and g++ (on Linux or WSL).

```
pip install -r requirements.txt
streamlit run app.py
```
