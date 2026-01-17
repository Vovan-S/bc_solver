# Bulls and Cows Solver

Little solver for [Bulls and Cows](https://en.wikipedia.org/wiki/Bulls_and_cows)
game with repetitions written in C++17. 

## Usage

See, how solver solves your number:

```sh
./bc_solver solve 1234
```

Let him play against you - you provide it with answers like `0B2C`:

```sh
./bc_solver guess # interactive mode
./bc_solver guess 1B2C 3B0C # batch mode
```

Count bulls and cows:

```sh
./bc_solver count 1234 2333 3333 # count (1234, 2333) and (1234, 3333)
./bc_solver count 1234 # interactive mode
```

Play against him (bash example):

```bash
./bc_solver count $(( RANDOM % 10000 ))
```

Gather stats of him playing against your number:

```sh
./bc_solver series 1234 2233
./bc_solver series # input number interactively
./bc_solver series --no-series 1234 2233 # print only stats
```

Options:

- `--verbose` - let solver print inner information about decision making;
- `--no-cache` - do not cache all possible bull and cows results (with default
  settings takes about 95M);
- `--seed <number>` - seed of random number generator;
- `--base <number>, --count <number>` - each digit in answer can have `base`
  possible values, every guess has `count` digits; everything is still printed
  in decimal.

See `./bc_solver --help` for all possible options.

## Build and run

There is one optional dependencies on OpenMP for my silly implementation to
work faster.

Build (CMake):

```sh
mkdir build
cd build
cmake ..
make
```

Build (No CMake):

```sh
c++ -fopenmp bc_solver.cpp cli.cpp -o bc_solver
```

This cli has a few commands.



See `./bc_solver --help` for possible command


## Algorithm

General strategy is to reduce set of possible numbers as much as possible each
move, until there is only one possible option.

Let $G$ be the set of all possible numbers, that one can use as a guess; in
classic game it would be set of all integers in $[0; 9999]$.

We say that $a, b \in G$ are bull-and-cow-equivalent wrt $g \in G$ if $a$ and
$g$ give same amount of bulls and cows as $b$ and $g$; it forms equivalence
relation $a \sim_g b$.

For some $P \subset G$ and $g \in G$ we have quotient set $P / \sim_g$, each
equivalence class in $P / \sim_g$ corresponds to a set of options that will be
possible after corresponding answer. Our goal is to get expected class to be
as small as possible. If we treat all options in $P$ as equally possible, so
the probability of the actual number being in class $C \in P / \sim_g$ can
be calculated as $|C| / |P|$ and the size of expected class then would be
$$expected\_size(P, g) = \sum_{C \in P / \sim_g} \frac{|C|}{|P|}\cdot |C|.$$

So, the algorithm goes as following.

At some step of the game we have set of all number that are still possible $P$.
If $|P| = 1$, then we should return the only option; if $|P| = 2$ we should
choose randomly and return this option. Otherwise we return
$$g^* = \arg \min_{g \in G} expected\_size(P, g).$$

## Implementation

Currently this is the most silly implementation of this algorithm that you can
think of: we go through **all** possible guesses and count frequencies of all
results appearing for all numbers that are still possible. And I use OpenMP to
run this iteration faster.
