# Evan Osterberg - Falling Sand Project


## Intro
My project is a simple falling-sand program written in C++ using Raylib. It’s a cellular automaton following simple rules to simulate gravity, density and material interactions between pixels on a grid. This site walks through some of my inspirations for the project, how the simulation works, how I organized my code, and some of the design choices and hurdles that I encountered along the way.

![Showcase](images/showcase.gif)

## Inspiration
I have always been very interested in games and programs with a simulation or physics aspect, and how within them it is possible to create larger reactions and scenes out of their most basic components. 

One of my inspirations and first exposure to the falling-sand genre dates back to my childhood, a mobile game simply titled The Sandbox. It had a large list of various materials that could interact between each other and a series of levels with different puzzle-type goals gamifying the concept. I’ve always enjoyed the concept of taking it a step beyond a simple simulation, into something more replayable that encourages experimentation.

A more recent inspiration for me was Noita, which takes the gamification of a sandbox concept far further. It’s a compelling roguelike full of world interaction and magic-wand-building mechanics, with many interesting physics features like a particle system and rigid bodies integrated seamlessly into the robust cellular automata/sandbox world. While very impressive, its scope is far, far larger than something I could reasonably draw from for my own project.

![Screenshots of The Sandbox and Noita](images/sandbox_noita.png)

Some more concepts that I drew design notes from for my own project are more classic examples: Powder Game and especially The Powder Toy. These are moreso in the realm of simple simulation, with a limited screen/grid and a freely available materials palette with rich interactions between them. While these have a far larger “cast” of materials to work with and systems like air pressure, Game of Life sims and circuit building, I studied their general basics such as how cells fall and stack to learn the simpler behaviors of basic materials in motion.

![Screenshot of The Powder Toy](images/powdertoy.png)

## Overview and Structure

### Window and Grid

The `main.cpp` file contains the most basic parts of the program, such as setting the window size and target FPS using raylib. The window is split into two parts, the simulated grid and a side panel for choosing materials and brush sizes. The grid itself is only a fraction of the window’s true size, scaled up 5x for easy visibility. In the main gameloop we manage all the mouse inputs and the side panel's button functionality, as well as calling the functions that simulate, render and draw everything in the grid.

This grid is divided into many “cells,” which are stored in an array indexed by the grid’s size and managed by the `Cell` struct and `cellGrid` class within grid.h. Each frame, this grid is written into a single image and uploaded as a single texture, instead of drawing every single pixel as separate rectangles. This saves a lot in terms of performance, rendering one object rather than having to manage thousands of smaller parts.

This grid needs to update every frame to allow for movement and interaction. For this, `Step()` individually checks every cell line by line, moving from the bottom-most rows up to the top. This allows for gravity to work in a coherent way, where the bottom-most pixels of a pile of material can move downward, then the ones above it into the space that’s left, etcetera. 

![Sand Falling](images/sand.gif)

The scan direction for each of these rows is alternated every frame, which prevents interactions from becoming biased in a particular direction. Grains will already fall left or right at random if both sides are open which eliminates most bias or "leaning," but if two compete for the same spot the side scanned first would always win, so alternating each frame evens this out.

### Area Search

Now that we have a grid and can read what’s in each position, we can start to add functions for looking at a particular spot’s neighbors and how they should react to one another. All these movement rules defined in `simulation.cpp` start with a 3x3 neighborhood search. It starts by looking down, then to the lower diagonals, then to the left and right horizontal positions. These checks follow the general “priority” of gravity, moving directly downward if possible, then falling down slopes if that bottom is full, and for certain materials like liquids sliding sideways along that 3-pixel floor in search of open space elsewhere. 

![Simple diagram of the 3x3](images/diagram.png)

*Sand would fall straight down (green) if its feet are open, and if not into a diagonal (yellow).    
If neither are open it stays still, or in some cases like Water move to the sides (red).*

### Material Flags

With the area search in place, we can determine which materials follow these various rules and when. To do this we assign each material these bits of logic using a flagging system, simple rules which work together to define how they behave in the grid world. For instance, Sand has the basic falling rule and one that lets it fall into diagonals adjacent to its feet. Walls and empty air have no rules, and just stay still. These are all stored in materials.h and `materials.cpp`, which defines each material and contains all the relevant stats, flags and colors they need.

![Table of materials](images/table.png)

Each of these flags have their own smaller systems that refine their behavior to work sensibly. For example, diagonal moves should check the direct horizontal sides as well, in order to prevent "squeezing through" a diagonal gap by only checking if the diagonal is open. Another is the `markUpdated` tag, which checks if a cell has already moved before attempting to move or place itself again, preventing itself from erratically being deleted or creating extra copies. All of this and more is defined for each flag within `simulation.cpp`.

### Density

Finally, we need a system to allow materials to move through each other, allowing heavier materials to sink beneath or sit above lighter ones. Each material is assigned a number, representing its density. Materials with a higher density will sink underneath ones with a lower number, treating them as an empty space while looking for suitable spaces to fall. Sand is heavier than water, and oil is lighter, allowing them to all stack atop each other and swap places when they meet.

![Density showcase](images/density.gif)

## Design Challenges
Most of the smaller issues I encountered in the making of this program were how certain materials would behave when moving or interacting with one another. Sometimes materials fell through the floor, didn’t swap with each other in a sensible way, or brought to light edge cases such as the diagonal gaps in walls. The process for creating all this logic required thinking in depth about how these cells would behave on both a small and large scale, and quite a bit of trial and error to tweak things once they were simulated in real time. 

One of these issues was an accidental second if-chain during the initial prototypes, which allowed sand to fall both straight downward and diagonally in the same frame. This led to an interesting effect where the sand would “spread” midair, fluttering in random directions as it fell. This didn’t quite fit my vision for sand but inspired me to add the dust element by adding a new falling behavior that moves diagonally when freely falling rather than straight to recreate it. Flipping the vertical direction can also create a gas like steam with the same rules!

<div style="display: flex; gap: 8px;">
  <img src="images/dust.gif" alt="Sand spreading midair" style="width: 50%; min-width: 0; height: auto;">
  <img src="images/steam.gif" alt="Steam spreading midair" style="width: 50%; min-width: 0; height: auto;">
</div>

The bigger issue that this project consistently faced was how I organized it. For the initial program it was contained entirely within the `main.cpp` file, with some unwieldy design choices like a lengthy if/else chain for all the materials rather than a more streamlined flag system. While somewhat fine for the most basic prototype, I needed to fix that as soon as possible. I moved all the flags and interactions into a separate materials.h file, but I was still not organized. 

My professor pointed out that it should still have further organization, splitting major components such as simulation steps, grid management and the materials table into their own files. The development process following this was immediately made much easier, with every feature in its own easy to locate place. As one of my first real programs developed solely by myself, I learned the hard way that organization of code is incredibly important, and should be a priority from the very beginning.

## Reflection
From the beginning I expected the physics to be the hardest part of this project. While definitely a major time sink, the real complexity came from keeping a growing list of behaviors organized. As the list of materials grows and interactions become more complex and varied, deliberate design becomes more and more important. The material flagging system I came up with is the part I'm most proud of, as it turned what started as a lengthy if/else chain with duplicated behavior for each material into a clean set of rules for every material to share and look from.

I also got some valuable practice iterating on feedback. After my professor's review I restructured the entire project into multiple separate files for materials, grid data management and simulation rules, and the results immidiately made new features such as steam much simpler to implement. 

Going forward, I'm going to start my projects with a more carefully planned data and file structure before delving into behavior, as those things are a lot harder to change later. I'm confident that with more time on this project I could expand it further with a larger grid, a larger palette of materials to flesh out, and potentially add more unique features to set it apart.