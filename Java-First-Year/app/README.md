# First-year Java labs app

A Streamlit app that compiles six of my first-year Java programs with `javac` and runs them with `java`. The Java files are read from this course folder and run unchanged; the app only supplies the typed input and data files and shows the output.

Tabs:

- **Simpletron simulator**: a machine-language simulator that loads an SML program from a file, runs it and prints a core dump. Source: `practice/SimpletronV2/other-versions/SimpletronV2.java`
- **Drunkard's walk**: a random walk from a lamp post, with the path drawn as a chart. Source: `labs/Lab9_1/other-versions/DrunkardsWalk.java`
- **Bean machine**: a Galton box simulation that prints each ball's path and a histogram of the slots. Source: `more-programs/LabTask1.java`
- **Quiz grader**: grades each student's answers in `QuizData.txt` against the key and prints the class average. Source: `labs/Lab9_2/src/lab9_2/Lab9_3.java`
- **Paystub**: weekly pay with weekday and weekend overtime from `PaycheckData3.txt`. Source: `labs/Lab6_3/src/lab6_3/Lab6_3.java`
- **Secret message**: pulls a hidden note out of the sentences in `SecretMsg.txt`. Source: `labs/Lab4_5/src/lab4_5/Lab4_5.java`

## Run it locally

Needs Python 3 and a Java Development Kit (`javac` and `java` on the PATH).

```
pip install -r Java-First-Year/app/requirements.txt
streamlit run Java-First-Year/app/app.py
```

On Streamlit Community Cloud, `packages.txt` asks for the JDK. If `javac` is still not on the PATH, the app looks for a JDK in `/usr/lib/jvm`, and if there is none it downloads Eclipse Temurin 17 once with the `install-jdk` package.

Only the open tab compiles and runs its program. A link can open one program directly with `?program=` and one of `simpletron`, `walk`, `bean`, `quiz`, `paystub` or `secret`, for example `https://java-first-year.streamlit.app/?program=paystub`.
