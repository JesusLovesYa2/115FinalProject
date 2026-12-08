//TODO - a 1-page report to explain how to use the application 

First, build the program. On a terminal, run 'make'. (If you are on a windows system do this in WSL, you can download WSL with "wsl --install" in the Windows PowerShell and then run "sudo apt update" and "sudo apt install build-essential" to ensure your system is up to date) This will automatically build the executable called 'main'. This can be run with no command-line parameters, with './main'.  

Maps are displayed in color. Text coloring indicates terrain, as does display character (when unoccupied), and background color is black (except for active paths, which are red). Maps are limited to 10x10, and coordinates are always 0-indexed (with top left being 0 0 and bottom right being (at most) 9 9. 

When the program starts, it prints 3 maps to the screen. They are numbered 1, 2, and 3. At the prompt, enter the number of the map to be selected. 

The next prompt is "Waiting for input ('h' for hint): ". This indicates the game has started. 

'h' displays a quick guide to available commands. 

'f' displays the current positions of all the characters in numeric form.

'd' shows the map without changing any values.

'c' or ' ' progresses the game by one step, moving all characters one space down their found path. 

's' selects a character. After entering 's', another prompt is given, asking for a name or coordinates. Coordinates are to be given as r c, with exactly one arbitrary character between them. (You can enter one coordinate, press enter, and then enter the second one.) If a valid name or occupied coordinate is entered, the character with that name or coordinate is chosen and another prompt asks for another coordinate. This is also to be given in r c, with exactly one arbitrary character between. 

'q' ends the program. The game performs no more actions, and will output "Program finished." before exiting back to the terminal. 


