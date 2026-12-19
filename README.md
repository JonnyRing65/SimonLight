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


About the HTML code file (levelSelector.html By: Tom Min):

- The HTML file is the control panel and live scoreboard for the game. It is a single file with no server behind it: you open it in Chrome (double-click the file) and it talks to the Photon 2 over the internet through the Particle Cloud. The page has four parts: a name box, the three level buttons, a "Live status" area with four colored pads that copy the board's LEDs, and the score tables (a top-10 leaderboard plus a "Memory data" table with stats for every game).

- The page and the board talk in two directions. When a player clicks a level, the page sends a request to the Particle Cloud that calls our selectLevel cloud function with "easy", "medium" or "hard". The firmware answers 1 if it started the game and -1 if a game is still running, so the page can show "Get ready" or an error instead of failing silently. For the other direction, the firmware publishes events named "simon" and the page keeps one connection open to the Particle Cloud (an EventSource), so every event the board sends shows up on the page right away without the page having to keep asking.

- The events the board sends are short pieces of text: "ready" when the board has just restarted, "start=easy" when a game begins, "show=RGBY" with the sequence for the current round, and "win=10", "fail=3" or "timeout=3" when the game ends. The page reads each one and updates the screen: the round number, "Your turn", "Wrong button", "Too slow" or "Cleared!".

- One problem I ran into was making the colored pads on the page light up at the same time as the LEDs on the board. My first idea was to send one event every time an LED turned on, but Particle only allows a device to publish about one event per second, so the longer sequences would have lost events. Instead, the board sends the whole sequence once per round, and the page replays it with the same timing as the firmware (500 ms on, 250 ms off). Those two numbers are defined in both files and have to match. The firmware also waits 600 ms (SYNC_DELAY_MS) after sending the sequence before it lights the LEDs, which gives the event time to reach the page so the two start at about the same moment.

- The scoreboard was the hardest bug to find. For a while it never updated after a game, and the cause was not in the HTML at all: the firmware never told the page that a game had ended, so the page had nothing to record. Fixing it meant adding the events above to Simon.cpp. The lesson for me was that when two devices are involved, you have to check both sides of the connection, not just the file that looks broken.

- Scores are saved with the browser's localStorage, which keeps data on that computer even after the page or the browser is closed. Every game is saved (name, level, score, result and date), not only the top 10, because we wanted to use the data to look at average memory performance. The score is the longest sequence the player repeated correctly. The "Memory data" table shows, for each level, the number of games, the average, the median and the percentage of players who completed the level. The page reminds the reader to compare averages within one level only, because a level's length caps how high its scores can go (nobody can score above 5 on Easy). A "Download CSV" button saves all the games as a spreadsheet file for analysis, and "Clear all scores" deletes the test games before a real session.

- I added a few protections so the page keeps working during a busy showcase. A player has to type a name before a level button works, and the buttons and name box are locked while a game is running so nobody can start two games at once. Each game can only be saved once, even if the same event arrives twice. If someone presses the RESET button on the Photon in the middle of a game, the board sends "ready" when it comes back online, and the page unlocks itself and does not save the unfinished game. Player names are written into the table as plain text, so typing HTML code as a name cannot break the page.

- Limitations: the scores only live in the browser they were recorded in, so the showcase should use one laptop and one browser, and the page has to be open while people play (a game that finishes while the page is closed is not recorded). The Particle access token is written in the file so the page works without setup, but because this repository is public, the token should be revoked after the showcase.

- To speed up development I used Claude (an AI assistant) to help write and debug the page and the cloud-event code in Simon.cpp. I described what we needed, reviewed and tested the code it gave me, and asked for changes when something did not fit our project.
