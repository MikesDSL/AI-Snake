<img width="352" height="288" alt="pathfinding" src="https://github.com/user-attachments/assets/ab37c453-b073-4bb6-a7b2-8cf952bcdd9d" />

# Snake Game
- Basic snake game with some pixel art assets and a cursed turtle snake
- Special game mode with an A* powered automatic pathfinding.
### Features
- Bunny target for some reason
- Automatic restarting with a visual death
- Collisions
- Fruit power up that makes the snake control itself for 10 seconds using A*
- Countdown timer
- Color changes depending on game mode
- Path visualizer at all times (guide)
- Snowflake heat zones, meaning the snake would rather avoid the snowflake in favor of other paths (depending). 
- Sprites (again)
### Controls
- LEFT ARROW
  - Go left
- UP ARROW
  - Go up
- RIGHT ARROW
  - Go right
- DOWN ARROW
  - Go down

### Dependencies
- Raylib (include lib and headers)

### A*
I decided to use A* because of its reputation and easy to implement heat calculations, as well as how fast/efficient it is.
However, it isn't exactly true to A* as the calculations I did are a bit weird BUT WORK WONDEFULLY. It checks the new tile's gCost and also adds a value depending on the heat zone level, with higher levels to make the avoidance more noticeable.

  ### Credits
  GeeksForGeeks https://www.geeksforgeeks.org/dsa/a-search-algorithm/
   - tweaked their A* implementation to fit into my code and use different data structures.

 Santino
   - saved me some headaches by explaining a few things I was having problems with more in depth and giving me some tips
