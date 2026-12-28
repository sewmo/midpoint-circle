# midpoint-circle

Draws a circle with the midpoint circle algorithm, in C and SDL2.

**Created:** February 2026 or earlier  
**Last changed:** February 2026 or earlier

## About

SDL2 has no function for drawing circles, so this program does it by hand. It calculates one eighth of the outline and mirrors it to get the other seven. The circle can also be filled, by drawing a line between each pair of mirrored points.

I use the same method in [verlet-points](https://github.com/sewmo/verlet-points) and [verlet-sticks](https://github.com/sewmo/verlet-sticks).

## Tools and libraries

- GCC
- [SDL2](https://www.libsdl.org) and SDL2_image

## Building

```
gcc main.c -o main $(pkg-config --cflags --libs sdl2 SDL2_image)
```

## Usage

```
$ ./main
```

Press Q to quit. The position, radius, thickness and fill are set in `myCircle`, in `main.c`.

## To do

- Nothing planned.

## Known bugs

- The window is titled "Image Viewer", left over from [c-image-viewer](https://github.com/sewmo/c-image-viewer).
- SDL2_image is included but not used.

## License

MIT, see [LICENSE](LICENSE).

Code by [sewmo](https://github.com/sewmo). Claude wrote this README and set up the repository.
