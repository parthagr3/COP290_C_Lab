all:
	gcc main.c globals.c grid.c formulas.c dependency.c parse.c queue.c bfs_and_toposort.c range.c set.c -o sheet -lm

