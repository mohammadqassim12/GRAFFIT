# GRAFFIT

A small social network in C. Users befriend each other and follow brands, and the program finds connections and makes suggestions by walking the graph.

![Output of the demo program](docs/demo.png)

## What it does

- Adds and removes users, friendships and followed brands
- Counts mutual friends
- Finds the shortest chain of friends between two people with a breadth-first search
- Suggests the person who shares the most brands with you
- Suggests the brand most similar to the ones you already follow

## Try it

```bash
make
./build/demo
```

`demo.c` is short, so it is a good place to try your own network.

## How it works

Every user keeps two linked lists sorted by name, one of friends and one of brands. Brands are linked to similar brands by an adjacency matrix, which is read from `brands.txt`: the first line lists the names and the rest is the matrix. To use more brands, edit that file and set `MAT_SIZE` when compiling.

## Tests

```bash
make test
```

This runs the course tests and `test_regressions.c`, with the address and undefined behaviour sanitizers on.

## Credits

Assignment 3 of CSCA48, Introduction to Computer Science II, at the University of Toronto Scarborough (2021). The course supplied the list helpers, the printing functions, the brand file loader and the first nine driver tests. I wrote the friendship, brand, search and suggestion functions, and later the demo and regression tests.
