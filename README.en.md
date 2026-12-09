<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                         LANGUAGE                                          | -->
<!-- |-------------------------------------------------------------------------------------------| -->
<div align="right">
  <a href="README.md">
    <img src="https://img.shields.io/badge/🇫🇷 Français-555555?style=for-the-badge" alt="Français"/>
  </a>
  <a href="README.en.md">
    <img src="https://img.shields.io/badge/🇬🇧 English-1e3a5f?style=for-the-badge" alt="English"/>
  </a>
</div>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                          HEADER                                           | -->
<!-- |-------------------------------------------------------------------------------------------| -->
<h1 align="left">📦 Sorting Center Project</h1>

<p align="justify">
This project is a C simulation of a simplified parcel sorting center, developed by a team of three as part of the system SAÉ. The center receives packages, validates them, sends them to three destination areas working in parallel, and keeps the statistics of each area and of the whole center up to date.
</p>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                    TECHNOLOGIES                                           | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## Technologies used

![C](https://img.shields.io/badge/C-00599C?logo=c&logoColor=white&style=for-the-badge) ![Linux](https://img.shields.io/badge/Linux-FCC624?logo=linux&logoColor=black&style=for-the-badge) ![HTML5](https://img.shields.io/badge/HTML5-E34F26?logo=html5&logoColor=white&style=for-the-badge) ![CSS3](https://img.shields.io/badge/CSS3-1572B6?logo=css3&logoColor=white&style=for-the-badge) ![Visual Studio Code](https://img.shields.io/badge/Visual%20Studio%20Code-007ACC?logo=visualstudiocode&logoColor=white&style=for-the-badge) ![Git](https://img.shields.io/badge/Git-F05032?logo=git&logoColor=white&style=for-the-badge) ![GitHub](https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white&style=for-the-badge) ![Make](https://img.shields.io/badge/Make-427819?logo=gnu&logoColor=white&style=for-the-badge)

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                         ABOUT                                             | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## About the project

<p align="justify">
Each package has a unique identifier, a destination area among A, B and C, and a weight in kilograms. The user reports incoming packages from the terminal. Each package is validated, meaning that the command format is checked, the identifier must never have been used before, the area must exist and the weight must be strictly positive, and it is then sent to its area. An invalid command displays an error without stopping the program, and the center stops automatically after 20 valid packages or when the user asks for it.
</p>

<p align="justify">
The center is made of three processes launched one after another. The main process reads the user's commands and forwards them to the sorting process. The sorting process relies on six threads: a main thread, a sorting and routing thread, one thread per area and a supervision thread that keeps the global state of the center up to date. Finally, the display process shows the state of the center in the terminal as colored boxes, records each package in a log split by sessions, and generates a web dashboard updated live.
</p>

<p align="justify">
Everything is written in C with POSIX system calls and the POSIX Threads library. Processes and threads communicate through named pipes, anonymous pipes and signals. The dashboard is an HTML and CSS page written directly by the display process, without any additional library.
</p>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                     ARCHITECTURE                                          | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## Architecture

<p align="justify">
The table below sums up the different links of the center and the communication mechanism used for each of them.
</p>

| Link | Mechanism |
|------|-----------|
| Main process → sorting process | Named pipe |
| Main thread → Sorting & Routing thread | Anonymous pipe |
| Sorting & Routing → areas A, B and C | Three anonymous pipes, one per area |
| Areas → Supervision | Shared anonymous pipe |
| Supervision → display process | Named pipe |
| Supervision → main thread, when the target is reached | SIGUSR1 signal |
| Sorting process → display process, for the ETAT command | SIGUSR1 signal |
| Sorting process → main and display processes, to stop | SIGTERM signal |

**Architecture diagram :**

<div align="center">
  <img src="docs/images/image.png" alt="Architecture diagram" width="800"/>
</div>
<br>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                        PREVIEW                                            | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## 📸 Preview

**Image of a package being processed in the terminal :**
<div align="center">
  <img src="docs/images/image1.png" alt="Package processing" width="400"/>
</div>
<br>

**Image of the ETAT command :**
<div align="center">
  <img src="docs/images/image2.png" alt="ETAT command" width="400"/>
</div>
<br>

**Image of input errors :**
<div align="center">
  <img src="docs/images/image3.png" alt="Input errors" width="400"/>
</div>
<br>

**Image of the web dashboard :**
<div align="center">
  <img src="docs/images/image4.png" alt="Web dashboard" width="800"/>
</div>
<br>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                          USAGE                                            | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## 🚀 Running the project

<p align="justify">
<b>Sorting center :</b> The project requires GCC, Make and a Linux system. To run it, go to the root of the project, compile it with the make command, then run ./bin/main. The program must always be launched from the root of the project, because the processes launch each other through the bin folder. The make clean command removes the files generated by the compilation.
</p>

```sh
make
./bin/main
```

<p align="justify">
<b>Commands :</b> Once the center is running, commands are typed after the &gt; prompt.
</p>

| Command | Description |
|---------|-------------|
| COLIS &lt;id&gt; &lt;destination&gt; &lt;weight&gt; | Reports an incoming package, for example COLIS 1 A 2.4 |
| ETAT | Shows the current state of the center and of each area |
| QUIT | Stops the sorting center properly |

<p align="justify">
<b>Log and dashboard :</b> The package log is located in the logs/packages.log file. To follow the center live, open the project folder in Visual Studio Code, then open the web/dashboard.html file with the Live Server extension by clicking the Go Live button at the bottom right of the editor. The page is updated every time a package is processed.
</p>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                    PROJECT STRUCTURE                                      | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## 📁 Project structure

```text
Sorting-center-project/
├── bin/                      # Generated executables
├── build/                    # Generated object files
├── docs/                     # Report and README images
├── include/                  # Headers : shared structures and box display
├── logs/                     # Log of processed packages
├── projectInstructions/      # Project subject
├── src/
│   ├── main.c                # Main process : command input
│   ├── sorting.c             # Sorting process : routing, areas and supervision
│   ├── display.c             # Display process : terminal, log and web page
│   └── box.c                 # Box display functions
├── web/                      # Web dashboard : HTML, CSS and images
├── LICENSE
├── Makefile
├── README.md
└── README.en.md
```

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                       LIMITATIONS                                         | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## Known limitations

<p align="justify">
The program must be launched from the root of the project, otherwise the processes cannot find each other. The web dashboard only reloads automatically with the Live Server extension : when opened directly in a browser, the page has to be refreshed manually to see the new values. Finally, stopping the program with Ctrl+C instead of the QUIT command stops the processes without going through the proper shutdown, and may leave the named pipes on the disk.
</p>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                       CONTRIBUTORS                                        | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## 👥 Contributors

Work carried out by a team of three as part of the system SAÉ at IUT Robert Schuman.

<div align="center">

[![rmax3iu](https://img.shields.io/badge/rmax3iu-1e3a5f?style=for-the-badge&logo=github&logoColor=white)](https://github.com/rmax3iu)
[![AgentOutsiders](https://img.shields.io/badge/AgentOutsiders-1e3a5f?style=for-the-badge&logo=github&logoColor=white)](https://github.com/AgentOutsiders)
[![yherlin67](https://img.shields.io/badge/yherlin67-1e3a5f?style=for-the-badge&logo=github&logoColor=white)](https://github.com/yherlin67)

</div>