#include "bc_solver.hpp"

#include <iomanip>
#include <iostream>

void interactive_play(Solver &solver) {
  solver.set_verbose(true);
  std::cout << "Input your number: " << std::endl;
  int number;
  while (std::cin >> number) {
    solver.reset();
    int guess, n = 0;
    do {
      guess = solver.guess();
      int result = solver.compare(guess, number);
      std::cout << ++n << ". " << std::setw(4) << std::setfill('0') << guess
                << " - " << solver.bulls(result) << "B, " << solver.cows(result)
                << "K" << std::endl;
      solver.feedback(guess, result);
    } while (guess != number);
    std::cout << "\nSolved in " << n << " moves!\n" << std::endl;
    std::cout << "Try another one! (Ctrl-D to exit): ";
  }
  std::cout << std::endl;
}

void interactive_guess(Solver &solver) {
  solver.set_verbose(true);
  std::cout
      << "I'm going to guess and you will be giving number of bulls and \n"
         "cows as two digit number (e.g. 21 for 2 bulls and 1 cow and  \n"
         "0 for none of bulls or cows). Let's start!\n"
      << std::endl;
  solver.reset();
  int n = 0;
  do {
    int guess = solver.guess(), result = -1;
    if (guess < 0) {
      std::cout
          << "Hmmm... I cannot solve this one, it seems to me that such \n"
             "combination of answers is impossible...\n"
          << std::endl;
      return;
    }

    std::cout << ++n << ". My guess is " << std::setw(4) << std::setfill('0')
              << guess << ". What do you say? ";
    while (result < 0 && (std::cin >> result)) {
      if (std::cin.fail() || result < 0 || result > solver.n_digits() * 10) {
        std::cout
            << "Something went wrong :( Make sure to input two digit number: ";
        std::cin.ignore(1000, '\n');
      }
    }
    if (result < 0) {
      std::cout << "exiting..." << std::endl;
      return;
    }

    int n_bulls = result / 10, n_cows = result % 10;
    solver.feedback(guess, n_bulls * (solver.n_digits() + 1) + n_cows);
    if (n_bulls == solver.n_digits()) {
      std::cout << "Yay! I won in " << n << "moves!\n" << std::endl;
      return;
    }
    std::cout << "Hmmm, " << n_bulls << " bull(s) and " << n_cows
              << " cow(s)...\n"
              << std::endl;
  } while (true);
}

void gather_stats(Solver &solver, int riddle, int n_tries) {
  std::vector<int> n_moves;
  n_moves.reserve(n_tries);
  for (int i = 0; i < n_tries; ++i) {
    solver.reset();
    int guess, n = 0;
    do {
      guess = solver.guess();
      solver.feedback(guess, solver.compare(guess, riddle));
      ++n;
    } while (guess != riddle);
    n_moves.push_back(n);
  }
  double mean = std::accumulate(n_moves.begin(), n_moves.end(), 0) /
                static_cast<double>(n_tries);
  double var = 0;
  for (int n : n_moves) {
    var += (n - mean) * (n - mean) / n_tries;
  }
  std::cout << std::setw(4) << std::setfill('0') << riddle << ", "
            << std::setfill(' ') << std::setprecision(2) << std::setw(4) << mean
            << ", " << std::setprecision(2) << std::setw(5) << var << std::endl;
}

void interactive_count(Solver::guess_t riddle) {
  BCCounter counter(riddle, 10, 4);
  std::cout << "Input four digit number to count bulls and cows!" << std::endl;
  while (!std::cin.eof()) {
    int number = -1;
    std::cout << "> ";
    if (!(std::cin >> number) || number < 0 || number > 9999) {
      std::cin.clear();
      std::cin.ignore(1000, '\n');
      std::cout << "Please, enter 4 digit number!" << std::endl;
      continue;
    }
    auto result = counter.count(number);
    int n_bulls = result / 5, n_cows = result % 5;
    std::cout << "Here is " << n_bulls << " bull(s) and " << n_cows
              << " cow(s)!" << std::endl;
    std::cout << "Enter another number (Ctrl-D to exit):" << std::endl;
  }
}

int main(int argc, char *argv[]) {
  Solver solver;
  // solver.use_cache_table(true);
  // interactive_count(1233);
  interactive_play(solver);
  // interactive_guess(solver);
  // gather_stats(solver, 1234, 10);
  // gather_stats(solver, 1233, 1000);
  // gather_stats(solver, 1212, 1000);
  // gather_stats(solver, 1333, 1000);
  // gather_stats(solver, 3333, 1000);
  return 0;
}
