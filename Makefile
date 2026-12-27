CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11

PROBLEMS = \
	problems/01_shortest_path_network \
	problems/02_minimum_spanning_network \
	problems/03_interval_scheduling \
	problems/04_knapsack_budget \
	problems/05_khayyam_pascal_triangle

all:
	@for dir in $(PROBLEMS); do \
		echo "Compiling $$dir/solution.c ..."; \
		$(CC) $(CFLAGS) $$dir/solution.c -o $$dir/solution.out || exit 1; \
	done

test: all
	@for dir in $(PROBLEMS); do \
		echo "Testing $$dir ..."; \
		$$dir/solution.out < $$dir/sample_in.txt | diff -u - $$dir/sample_out.txt || exit 1; \
	done
	@echo "All sample tests passed."

clean:
	@for dir in $(PROBLEMS); do \
		rm -f $$dir/solution.out; \
	done

.PHONY: all test clean
