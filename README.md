# Intro
This is a collection of four memory allocators I made. I've worked with embedded systems in the past and wanted to better explore how memory allocations actually work, so I spent some time exploring memory allocation and wrote four implementations that were interesting to me.

Among these, I wrote functions for arena, bump, pool, and slab allocation.

They are primarily tested on linux. slab allocation may have some bugs pertaining to multiple allocations.

Simply run the included compiled binary to run the test file.. Usage of functions can be inferred in header files or in the test file. Should be self explanatory.

This was built in C after studying other implementations of allocators.