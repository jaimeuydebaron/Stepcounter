::: center
ENCE361 Step Counter Project: README

**Jaime Uy De Baron, 99044236, Josh Bergerson, 16319935**

\*Corresponding author. E-mail:
[juy13@uclive.ac.nz](juy13@uclive.ac.nz){.uri},
[jbe165@uclive.ac.nz](jbe165@uclive.ac.nz){.uri}
:::

# Introduction {#sec1}

The ENCE361 Step Counter project tasked the development of a device that
tracked a user's steps. The device included an STMicroelectronics
STM32C071 Nucleo microcontroller with an additional RCAP expansion
board. A program was developed to track, document, and display step
counts and step goals of the system's user.

# Overall Description

The program was written in the STM32CubeIDE framework. The crucial
program implementations are detailed:

- The code was structured with several modules that were built using a
  hardware abstraction layer (HAL).

- The modules were polled at different frequencies. Polling was
  controlled by an interrupt triggered scheduler.

- A finite state machine (FSM) was implemented to control the complex
  behaviour of the device's different display settings.

- Step detection utilised peak and period detection to ensure accuracy.

Hardware functionality was interconnected with these program
considerations. The joystick was used to control the user interface
display:

- By moving the joystick to the left or right, the user can switch
  between display states and view their current steps, goal progress,
  and distance travelled.

- By moving the joystick up and down, data can be presented with
  different units depending on the user's preference.

- Depressing the joystick while viewing the goal progress allows the
  user to set the goal with the aid of a variable resistor.

- Long pressing the joystick saves the goal, whereas a short press
  reverts to the old goal.

- 4 LEDs allow the user to observe goal progress through the use of
  pulse width modulation.

- By double tapping the down button, 'Test Mode' can be initiated. Test
  mode allows the user to test all functions of the board and increment
  the step counter with the joystick or button.

# Modularisation

Modules were used effectively to abstract code and handle distinct
tasks. The relationships between each module are displayed in Figure
[1](#fig: dependency graph){reference-type="ref"
reference="fig: dependency graph"}.

![Final dependency tree.](Dependency Graph.png){#fig: dependency graph
width="15cm"}

The dependency graph highlighted cohesion and limited coupling in the
code. The main modules in the first layer were `task_blinky`,
`task_buttons`, `task_joystick`, `task_display`, and `task_imu`. The
code was divided into these main sections so that each module had a
defined task:

- `task_blinky` controls the LEDs.

- `task_buttons` reads button information and processes its outputs.

- `task_joystick` reads the ADC, the joystick information, and processes
  joystick output.

- `task_display` controls screen changing.

- `task_imu` is responsible for peak-period and, thus, step detection.

A key benefit of using this modularised approach was minimised coupling.
This made editing and troubleshooting easier as modifying one module had
little impact on other modules. Additional modules were generated to
further abstract the code: `task_goal`, `peak_detection`, `lp_filter`,
`task_steps`, and `task_buzzer`. The first layer utilised the second
layer of abstraction to complete specific tasks, i.e. joystick
displacement information was passed to `task_steps` for processing.

Earlier iterations of the code encountered race conditions and shared
data problems regarding struct information. Developing one module to
handle steps was advantageous because it ensured consistency with step
information. Changing and setting the goal was handled with `task_goal`.
An FSM tracked if the goal could be changed. `task_imu` required the
`lp_filter` and `peak_detection` modules to handle the step detection.
`task_imu` has an inclusion of `task_steps` so that the step counter can
be incremented once a step is detected.

Certain module inclusions were overlooked due to time constraints.
`peak_detection` has an inclusion of `task_buttons` but is unused.
Following an earlier internal milestone, `task_pwm` became unused but
was left in the program.

Other improvements to the modularisation can also be made. The coupling
between\
`task_joystick`, `task_steps`, and `task_buttons` can be reduced.
Likewise, the same can be done with `task_steps` and `task_imu`. This
would simplify the modularisation of the program. Thus, reducing
troubleshooting difficulties and improving code readability.

# Firmware

The main module, `app.c`, contained the interrupt triggered scheduler.
This handled the frequency that tasks were called. This module also
initiated some key structs such as `system_info_states_t`,
`system_info_units_t`, `system_info_steps_t`, and `system_info_goal_t`.
These structs were used to pass information about the current state of
the program between modules. This was beneficial for simplicity as all
information handling was standardised across all modules and shared-data
issues were eliminated.

## `task_blinky.c`

`task_blinky.c` is scheduled at 2 Hz and controls all LEDs on the board.
The low frequency was chosen as the task did not require constant
updating. This also reduced CPU loading. The task turns on LED DS1 to
indicate that the program is in testing mode. Four LEDs in a diamond
illuminate to give a visual representation of the goal progress. This is
done in a circular-sequence to indicate 25%, 50%, 75%, and 100% progress
completions. Executing `task_blinky.c` takes $71 \text{\space} \mu s$.

## `task_buttons.c`

`task_buttons.c` is scheduled at 67 Hz and handles the operation of the
buttons. `task_buttons.c` checks to see if a button has been pushed once
each cycle. Double tapping the down button switches to testing mode.
Pushing the up button while in testing mode calls the `task_steps.c`
module. This increments the step count by 80. Executing `task_buttons.c`
takes $104 \text{\space} \mu s$.

## `task_joystick.c`

`task_joystick.c` is scheduled at 67 Hz and monitors the joystick input.
This speed was chosen to ensure the joystick is sufficiently responsive.
Moving the joystick to each side changes the display state from 'Current
Steps' to 'Goal Progress' to 'Distance Travelled'. This is done with a
Mealy FSM which eliminates display conflicts. The display FSM is in
`task_display`. Moving the joystick up changes the units that are
displayed from either kilometres to yards or from steps to a percentage
of the goal completed. `task_goal.c` uses `task_joystick.c` to detect if
the joystick has been depressed for one second. This allows the user to
set a goal. `task_joystick.c` reads all ADC data, including the
potentiometer and joystick position. This is done so that the ADC data
could all be extracted in one place. The potentiometer reading is passed
to `task_goal.c` which handles the goal adjustment. Once a goal is
reached, `task_buzzer.c` is called to alert the user a goal has been
reached using the buzzer sound. `task_joystick.c` takes
$186 \text{\space} \mu s$ to execute.

## `task_display.c`

`task_display.c` is called at 7 Hz. A scheduler frequency of 4 Hz
produced a delayed display-change response. 7 Hz was the lowest
frequency that provided seamless response and this also minimised CPU
loads. This task updates the user interface. `task_display.c` is given
the struct variables which include step, state, unit, and goal
information. The data is extracted and printed to the display. The
display task takes the longest to execute at $3197 \text{\space} \mu s$.

## `task_imu.c`

`task_imu.c` is called at 200 Hz and uses readings from the built-in IMU
to create an acceleration magnitude. The higher frequency improved step
detection accuracy for the chosen detection method. The low pass filter
module filters unwanted noise out of the IMU readings with a moving
average filter. The filter fills a buffer with a size of 40. The filter
applies a correction to the raw data values. Calibration involved
resting the device on a surface at different orientations. This was done
to normalise directional magnitudes so that the acceleration magnitude
is consistent regardless of device orientation. The peak detection
module is called to determine if the acceleration magnitude satisfies
the requirements for a step.

One critical benefit of this design was the peak-period detection logic.
This method utilises a combination of two thresholds and two timers to
accurately detect steps. It was observed that a complete step followed
an oscillation pattern where the magnitude increased above then below
the waveform's average, as seen in Figure
[2](#fig: python graph){reference-type="ref"
reference="fig: python graph"}. This method eliminated double step
counting and pace-sensitive detection issues seen during testing.

![Graph of acceleration magnitude while walking at a consistent
pace.](Python Terminal graph.png){#fig: python graph width="15cm"}

From the graph, values for the upper and lower thresholds were selected
in addition to the expected period of a step. Once the upper
acceleration bound is reached, the first delay timer starts to ensure
that multiple peaks are not detected. After the first timer, a second
timer is started and the program looks to detect the lower bound. If the
lower threshold is met before the second timer finishes, then a step is
registered and task steps is called to increment the count.

This graph was generated with a Python peak detection program that
plotted the real-time acceleration magnitude generated by the device's
IMU and the calibration program. The program was provided within a forum
related to this project.

## CPU Load Analysis

::: {#tab:task_times}
  **Task**                      **Task Frequency**   **Time ($\mu$s)**
  --------------------------- -------------------- -------------------
  `blinky_task_execute()`                        2                  71
  `button_task_execute()`                       67                 104
  `joystick_task_execute()`                     67                 186
  `display_task_execute()`                       7                3197
  `imu_task_execute()`                         200                 683

  : Operation frequency and execution time of various tasks in
  microseconds.
:::

[]{#tab:task_times label="tab:task_times"}

CPU load was calculated using the following equation.

$$Load = \sum T_k \times P_k$$

The total CPU load was 17.9%. Therefore, no processes are slowed down by
other functions, and thus the program operates as intended.

## Discussion and Conclusion

However, the modularisation of the program has its trade-offs. Module
dependency involved interchanging between multiple layers (Figure
[1](#fig: dependency graph){reference-type="ref"
reference="fig: dependency graph"}). This complicated troubleshooting
and editing as these required visiting multiple files and ensuring their
intended operation.

The dependency tree was analysed and an ideal dependency tree was drawn
(Figure [3](#fig: dependency graph ideal){reference-type="ref"
reference="fig: dependency graph ideal"}).

![Ideal dependency
tree.](Dependency Graph Ideal.png){#fig: dependency graph ideal
width="15cm"}

The key discrepancies between the ideal and actual dependency trees are
as follows:

- `app.h` should not be included in each lower layer C source file.

- Same-layer files should have reduced coupling.

- Categorisation of functions and tasks should have followed more
  rigorous guidelines.

`app.h` was included in most source files as the keys structs were
initialised and stored here. The initial program involved a
`system_info` struct being called in each source file and assigned
values with a `get_system_info` function. However, this produced
multiple copies of the original struct that introduced read information
issues.

The solution was to pass the same struct into each source file using a
get function. This handled all read cases. When writing information, the
modularised source file would call a function defined in `app.h` that
assigned a value to the struct element. Further improvement to this
method included separating the large `system_info` struct into multiple
structs of different type: states, units, step information, goal
information.

However, this required the inclusion of `app.h` in all lower-level C
source files. Future practice should be to define these structs in key
files outside of `app.h`. This is related to categorising functions and
their modules more appropriately. Certain functions can be included in
different files more related to their usage. This would also reduce the
coupling between modules, simplifying the dependency tree.

# Conclusions

Overall, the project succeeded in the aim of developing a robust step
counter. The step counter met all initial specifications and provided an
intuitive, user-friendly solution to the brief. The step detection logic
was robust and accurately detected walking at varying paces. Modular
design choices in the code development allowed for adequate cohesion and
minimised coupling between modules.

The early program development encountered breakthroughs and challenges.
Certain issues were met. These affected internal project deadlines.

To detect joystick button depression and release, a switch-case
statement was required. Prior to this, the program used button check
functions and if statements. This function was, ultimately, reliable and
satisfied the necessary specification requirements.

Handling saving and not saving the newly-set goal produced a large,
long, and complex function that was to be reduced into smaller
functions. With adequate time, this function could have been shortened
and modularised.

Checking button depression and ensuring switch debouncing was eliminated
was initially difficult. However, the use of a boolean variable to track
recent button depressions and signals to reset this variable made this
process easily replicatable throughout the program. Most state-switching
and button-related functions utilised this logic and all seemed to
operate as required.

Initially, the recommended peak detection method proved unreliable when
steps were taken at varying magnitude and frequency. Thus, research was
was undertaken and it was found that certain pedometers utilised
peak-period detection to ensure step detection accuracy.

Likewise, minute details within the operation of the board were
scrutinized. This demonstrated that repeated and in-depth edge-case
testing is always required to ensure milestone conditions are met.

Finally, certain portions of the program were not up to personal
standards. Time constraints and coexisting assignments reduced time
spent on the project. Thus, a full revision of the program was not
completed. In future, the code should be reviewed. This would ensure
that the program is well-understood for developments made by subsequent
teams.
