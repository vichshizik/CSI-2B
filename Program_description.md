# Interface overview
## Main window
![Interface of the main window](https://github.com/vichshizik/CSI-2B/blob/main/Interface_MainWindow.png)

<sub><sup> F5 in the program doesn't work (a feedback from the smartest user).</sub></sup>

### 1. The potential graph
The potential graph is shown as the blue line with red cicles, which represent points of the computational grid.

You can navigate through the graph:
- hold the left mouse button to move it;
- scroll the mouse wheel to scale up and down the graph;
- scroll the mouse wheel at axes to scale it up and down.

Besides that, coordinates are shown at the tip of the mouse cursor.

### 2. Fields for entering parameters of the problem
| Variable          | Valid value                     | Type of value | Description |
| ---               | ---                             | ---           | --- |
|R<sub>min</sub>    | 0&le;R<sub>min</sub><&infin;    | Real          | The lower limit of the calculation mesh |
|R<sub>max</sub>    | 0&lt;R<sub>max</sub><&infin;    | Real          | The upper limit of the calculation mesh |
|h                  | 0&lt;h<R<sub>max</sub>          | Real          | The step of the calculation mesh. There must be at least three equidistant points |
|h<sub>spl</sub>    | 0&lt;h<sub>spl</sub><h          | Real          | The step of spline interpolation |
|m<sub>1</sub>      | 0&lt;m<sub>1</sub><&infin;      | Real          | The mass of the first particle |
|m<sub>2</sub>      | 0&lt;m<sub>2</sub><&infin;      | Real          | The mass of the second particle|
|l                  | 0&le;l<&infin;                  | Integer       | The orbital quantum number |
|R<sub>ch(m1)</sub> | 0&le;l<&infin;                  | Real          | The rms charge radii of the first particle |
|R<sub>ch(m2)</sub> | 0&le;l<&infin;                  | Real          | The rms charge radii of the second particle |
|Units              |                                 |               | Units selection for output results |

### 3. The field for entering the potential equation
The potential can be entered as mathematical expression over "r". Full list of possible functions to use can be found on [ExprTk website](https://www.partow.net/programming/exprtk/index.html).
In the table a few possible examples of potentials are provided.

| Potential | Mathematical form | Entering form |
| --- | --- | --- |
| Spherically symmetric harmonic oscillator | $V\left(r\right) = \dfrac{\mu\omega^{2}r^{2}}{2}, \omega=1, \mu=1$ | `r*r/2` |
| Woods-Saxon | $V\left(r\right) = \dfrac{V_{0}}{1+\exp\left(\dfrac{r-b}{a}\right)}, V_{0}=-40, b=1.2, a=0.5$ | `-40/[1+exp([r-1.2]/0.5)]` |
| Lennard-Jones | $V\left(r\right) = 4\epsilon\left[\left(\dfrac{\sigma}{r}\right)^{12} - \left(\dfrac{\sigma}{r}\right)^{6}\right], \epsilon=1, \sigma=1$ | `4*[(1/r)^12-(1/r)^6]` |

### 4. Save/load buttons for parameters
These buttons are used to save/load program parameters as a file. After pressing the button the user can select folder and name of the file, which is saved as `.ini` format. In some cases, you can reset current config file by deleting 'config.ini' file at the program's directory path while the program is closed.

### 5. Settings button
This button is used to change program settings. More info in [Settings window paragraph](#Settings-window).

### 6. Calculate button
The button is used to start calculations. [Results window](#Results-window) will appear after calculations are done. Also, there are estimated RAM usage and elapsed time of calculations above the button.

## Settings window
![Interface of the settings window](https://github.com/vichshizik/CSI-2B/blob/main/Interface_Settings.png)

### 1. Decimal point setting
This setting sets the number of digits after decimal point on [the potential graph](#The-potential-graph).

### 2. Display parameters of the potential graph
Sets displaying bounds of [the potential graph](#The-potential-graph).

| Variable                  | Valid value                     | Type of value | Description |
| ---                       | ---                             | ---           | --- |
|Visual R<sub>min</sub>     | 0&le;R<sub>min</sub><&infin;    | Real          | The lower limit of displaying [the potential graph](#The-potential-graph) |
|Visual R<sub>max</sub>     | 0&lt;R<sub>max</sub><&infin;    | Real          | The upper limit of displaying [the potential graph](#The-potential-graph) |
|Step                       | 0&lt;h<R<sub>max</sub>          | Real          | The step of displaying [the potential graph](#The-potential-graph) |

## Results window
![Interface of the results window](https://github.com/vichshizik/CSI-2B/blob/main/Interface_Result.png)

There is a limit of result windows that can be opened simultaneously which is equal to 256.

### 1. Wave/Radial function graph
Displays the wave/radial function of the [corresponding energy state](#Selected-energy-state-value).

### 2. Parameters of a problem
Parameters for the solved problem. It can be copied by clicking the left mouse button.

### 3. Mesh points switch
Checking/unchecking the checkbox shows/hides the mesh of spline interpolation.

### 4. Change function type
Changes the function type between radial and wave forms [on the graph](#Wave/Radial-function-graph).

### 5. Overall charge radius
Charge radius of the two-body system. It can be copied by clicking the left mouse button.

### 6. Save file button
A button for saving results. More info in [Save file Window](#Save-file-window).

### 7. Selected energy state value
Selection of the energy state to display corresponding [wave/radial function](#Wave/Radial-function-graph).

### 8. Charge radius of an energy state.
Charge radius of the corresponding [energy state](#Selected-energy-state-value).

### 9. Flip function button.
Flips the corresponding radial/wave function. It affects the data being saved in [Save file window](#Save-file-window).

## Save file window
![Interface of the save file window](https://github.com/vichshizik/CSI-2B/blob/main/Interface_SaveFile.png)

### 1. Function types selection to save
Selects what type of functions to save.

### 2. A prefix name for files
A prefix name that can be defined when saving results.

### 3. Energy states selection to save
Checking a desired energy state saves the corresponding wave/radial function of it.

### 4. Information about saved files

### 5. Change destination folder button
A button to select a desired folder where results can be saved.

### Example of saved file
![Saved Result](https://github.com/vichshizik/CSI-2B/blob/main/Saved_result.png)

# Calculation examples
## Example 1
The potential $V\left(r\right) = -7.5r^{2}\exp{-r}$ with $m_{1} = 1, m_{2} = 1, l=0$ using the calculation mesh $h=0.5$ and the spline mesh $h_{spl} = 0.1$ in the interval $R_{min} =0, R_{max} = 10$ gives energies in the table below. Calculated functions are located at [Example 1](https://github.com/vichshizik/CSI-2B/tree/main/Examples/Example%201) folder.
| Energy                    | $<r_{state rms}>^{1/2}$   |
| ---                       | ---                       |
|$E_{0}=-3.1045  $          | $1.476$                   |
|$E_{1}=-1.45705 $          | $3.124$                   |
|$E_{2}=-0.330077$          | $7.273$                   |


![Saved Result](https://github.com/vichshizik/CSI-2B/blob/main/Examples/Example_1.png)

## Example 2
