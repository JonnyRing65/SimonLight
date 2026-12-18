# SimonLight
Memory game

Team members:
- Jonny Ring
- Tom Min
- Nicholas Avikainen

Description of project:
Problem:  People recovering from the side effects of strokes may have reaction and memory problems. Medical professionals need a way to assess the current state of a patient to see if they have any side effects related to cognition that need attention.

Solution: 
Our solution to this problem is a user-friendly device that uses LED lights and corresponding colored buttons to assess memory and reaction time. An accompanying HTML-based website will track patients' scores and allow test proctors to adjust difficulty levels and select different testing modes, including easy, medium, hard, and incremental. Cloud connectivity will enable real-time data collection and score tracking, allowing healthcare professionals to compare results across multiple testing sessions and identify potential changes in cognitive performance.
The device will be controlled through the website, where test proctors can initiate assessments and configure testing settings. Once the test begins, the patient will be prompted to start after an initial sequence of flashing lights. The LED lights will then illuminate in a specific color sequence, which the patient must memorize and reproduce by pressing the corresponding colored buttons. As the test progresses, the sequences will become increasingly longer until the patient can no longer correctly recall them. Once an incorrect sequence is entered, the assessment will end, and the results will be recorded.
Stretch: We also plan on developing an algorithm that creates levels with a different sequence each time if the player wants a surprise level, since we would imagine that it would get rather boring after a while if it was always the same levels played over and over again. 
To incorporate reaction-time testing into the memory assessment, the patient will be required to wait for an audible buzzer before reproducing the color sequence. The device will measure the time between the buzzer and the patient's first button press, providing an additional measurement of their reaction time alongside their memory performance.

List of project files:
- levelSelector.html
- Simon.cpp

Hardware components:
- 4 LED lights
- 24 Jumper wires
- 2 Capacitors
- Photon 2 board
- 4 Buttons
- 2 220 ohm resistors

Circuit diagram:
![Image contains a full design of the circuit our group created with four LEDs and four buttons](Simon/src/images/photon2_circuit_corrected.png)

About the firmware code file (Simon.cpp By: Jonny Ring):

- The code is relatively simple in terms of the way it turns the LEDs on and off when various commands are. I decided to use some of the base syntax learned in other IOT labs to create this codebase which is why a lot of looks pretty familiar to students that are also in EE1301 and teaching staff. 

- Each of the levels are stored in an array of chars where the chars are the colors the user is prompted to repeat. I decided to go beyond the lessons we learned in class by using the static_assert() method to check that all of sizes of the level arrays were less than or equal to the max size since it saves space in the file rather than writing out a bunch of unnecessary lines of code in the loop method just to check a few things. 

- At the start, the user is prompted to choose a level from the HTML interface with a cloud function called selectLevel. When the user clicks a level, the cloud function assigns the pattern pointer variable the memory address of the chosen level array. 

- What I learned during the coding process however, was that the button's plates would sometimes connect when they shouldn't be which would cause the buttons to register as "pressed" when it should be off. This is why I had to come up with a solution for the "bouncing" by creating a function called waitForButton() which is called every time the user is prompted to press one of the buttons. The function uses both a while and for loop to first check that the pin is read as HIGH for more than 25 milliseconds it proceeds to the next loop which delays for 10 milliseconds until the user stops pressing the button and returns the char value for the color of the button the user pressed. 

- Another thing I implemented personally was a blink function since surprisingly one of the most annoying things I found during the testing process was that there was no clear indication on whether a user had won or entered something incorrectly, so I decided to create a blink() function that blinked the LEDs a chosen number of times whenever the user either beat the level (10 blinks) or entered the wrong button (1 blink). 

- In order to speed up the coding process of this project, I decided to write in my notes app how I wanted the code to be structured and designed. Afterwards I fed my notes into Claude along with any extra description on how I wanted the codebase to be written and it gave me back some starter code to edit. 


About the HTML code file (levelSelector.html By: Tom Minn):

- 
