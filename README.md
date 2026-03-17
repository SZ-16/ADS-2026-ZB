How to run the code:

Option 1 — Terminal: Open the Terminal inside CLion, type cmd to switch to the Windows command prompt, then run:
Leaderboard.exe < input.txt
Median.exe < input.txt

Option 2 — Edit Configurations: 
Go to the top-right dropdown next to the Run button, click Edit Configurations, select your target (e.g. Leaderboard), clear the 
Program arguments field so it is completely empty, then find the "Redirect input from" field and browse to your input.txt file. Click OK and press the green Run button. The output will appear in the Run panel at the bottom.The input file should contain one command per line. For the leaderboard, valid commands are ADD name score, UPDATE name delta, REMOVE name, and TOP k. For the median, valid commands are ADD number, REMOVE number, and MEDIAN. If you want to type commands manually instead of using a file, just run the executable without < input.txt, type your commands one per line, and press Ctrl+Z followed by Enter when you are done.
