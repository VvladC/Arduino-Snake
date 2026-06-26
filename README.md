# **Snake on ESP32**

A Snake game running on an ESP32 microcontroller, displayed on a 128x64 OLED screen. Controlled with just 2 buttons for direction.
How it works
The snake is made up of block pieces drawn on a grid. Movement is handled by shifting each piece to the position of the one in front of it — the last piece moves to where the second-to-last was, all the way up to the first piece which moves in the chosen direction. This creates the illusion of a moving snake.
When the snake eats an apple, a new piece is added to its length instead of removing the last one, making it grow.

## **Controls**

Button 1 → turn left
Button 2 → turn right

## **Difficulty**

The game starts slow and automatically speeds up twice over time (after 1 minute and 2 minutes), going from casual to pretty fast.

## **Hardware**

ESP32
128x64 OLED display (I2C)
2 push buttons (pins 23 and 19; if your buttons are wired differently, make sure to change the button defines accordingly )

## **Libraries**

U8g2 — for driving the OLED display
Wire — for I2C communication

## **Game Over**

On death, the game shows one of several random messages with the sole purpose to get on your nerves. On winning (filling the entire grid ) it still finds a way to throw a remark at you.
