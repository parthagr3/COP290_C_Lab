all:
	gcc main.c globals.c grid.c formulas.c dependency.c parse.c queue.c bfs_and_toposort.c range.c set.c -Wall -Wextra -O3 -o sheet -lm

