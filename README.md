# Description
CSI-2B is a program for solving radial Schrodinger equation using cubic spline interpolation method. Solver for two-body radial Schrodinger equation using spline-interpolation method. The CSI method is implemented as standalone program written on C++ language using [Qt 6 framework](https://www.qt.io/). CSI-2B uses [ExprTk library](https://www.partow.net/programming/exprtk/) for parsing mathematical functions, [QCustomPlot library](https://www.qcustomplot.com/) for graph display and [Eigen library](https://libeigen.gitlab.io/) for matrix computations.
You can check out the documentation [here](./Program_description.md).

# Prerequisites
- Windows: `Microsoft Visual C++ Redistributable`
- Linux: `xcb-cursor0` or `libxcb-cursor0`
- MacOS: `none`

# Installing

There are two ways to get the program.
1. Download pre-compiled version for desired platform on [release page](https://github.com/vichshizik/CSI-2B/releases).
2. Compile the program using the provided source code in the repository, download [Eigen library](https://libeigen.gitlab.io/) and put it in the project folder. The program compiles on C++ 2020 standard.
