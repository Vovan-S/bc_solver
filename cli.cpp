#include "bc_solver.hpp"

#include <iomanip>
#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include <string_view>

bool solve_iterate(Solver &solver, Solver::guess_t number,
                   Solver::guess_t &guess, Solver::result_t &result) {
  guess = solver.guess();
  if (guess == number) {
    return true;
  }
  result = solver.compare(number, guess);
  solver.feedback(guess, result);
  return false;
}

void solve_one(Solver &solver, Solver::guess_t number) {
  solver.reset();
  int n = 0, guess;
  Solver::result_t result;
  while (!solve_iterate(solver, number, guess, result)) {
    std::cout << ++n << ". " << std::setw(4) << std::setfill('0') << guess
              << " - " << solver.bulls(result) << "B" << solver.cows(result)
              << "C" << std::endl;
  }
  std::cout << ++n << ". " << std::setw(4) << std::setfill('0') << guess
            << " - " << "I solved it in " << n << " moves!" << std::endl;
}

void solve_interactive(Solver &solver) {
  std::cout << "Input your number: " << std::endl;
  int number;
  while (!std::cin.eof()) {
    if (!(std::cin >> number)) {
      if (std::cin.eof()) {
        std::cout << "exiting..." << std::endl;
        return;
      }
      std::cerr << "Please, enter number (Ctrl-D to exit): ";
      std::cin.clear();
      std::cin.ignore(1000, '\n');
      continue;
    }
    solve_one(solver, number);
    std::cout << "Try another one! (Ctrl-D to exit): ";
  }
}

bool parse_bulls_and_cows(Solver &solver, std::string &s,
                          Solver::result_t &out) {
  std::stringstream parser(s);
  int bulls, cows;
  char sep;
  if (parser >> bulls >> sep >> cows && (sep == 'b' || sep == 'B')) {
    if (bulls < 0 || bulls > solver.n_digits()) {
      std::cerr << "Invalid number of bulls: " << bulls << std::endl;
      return false;
    }
    if (cows < 0 || cows > solver.n_digits()) {
      std::cerr << "Invalid number of cows: " << cows << std::endl;
      return false;
    }
    out = solver.to_result(bulls, cows);
    return true;
  }
  std::cerr << "Invalid format of bulls and cows: " << s
            << "\nPlease, enter them like this: 1B3C for 1 bull and 3 cows and "
               "0B0C for none."
            << std::endl;
  return false;
}

void interactive_guess(Solver &solver) {
  std::cout
      << "I'm going to guess and you will be giving number of bulls and \n"
         "cows in format 1B3C for 1 bull and 3 cows or 0B0C for none.\n"
         "Let's start!\n"
      << std::endl;
  solver.reset();
  int n = 0;
  do {
    int guess = solver.guess();
    Solver::result_t result;
    if (guess < 0) {
      std::cout
          << "Hmmm... I cannot solve this one, it seems to me that such \n"
             "combination of answers is impossible...\n"
          << std::endl;
      return;
    }

    std::cout << ++n << ". My guess is " << std::setw(4) << std::setfill('0')
              << guess << ". What do you say? ";
    std::string user_input;
    while (std::getline(std::cin, user_input) &&
           !parse_bulls_and_cows(solver, user_input, result)) {
      std::cout << "Please, try again: ";
    }
    if (std::cin.eof()) {
      std::cout << "exiting..." << std::endl;
      return;
    }

    if (solver.bulls(result) == solver.n_digits()) {
      std::cout << "Yay! I won in " << n << " moves!\n" << std::endl;
      return;
    }
    solver.feedback(guess, result);
    std::cout << "Hmmm, " << solver.bulls(result) << " bull(s) and "
              << solver.cows(result) << " cow(s)...\n"
              << std::endl;
  } while (true);
}

void gather_stats(Solver &solver, int riddle, int n_tries, bool print_series,
                  bool print_stats) {
  std::vector<int> n_moves;
  if (print_stats) {
    n_moves.reserve(n_tries);
  }
  for (int i = 0; i < n_tries; ++i) {
    solver.reset();
    int guess, n = 0;
    do {
      guess = solver.guess();
      solver.feedback(guess, solver.compare(guess, riddle));
      if (print_series) {
        std::cout << guess << ' ';
      }
      ++n;
    } while (guess != riddle);
    if (print_series) {
      std::cout << std::endl;
    }
    if (print_stats) {
      n_moves.push_back(n);
    }
  }
  if (!print_stats) {
    return;
  }
  if (print_series) {
    std::cout << std::endl;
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

void help_message() {
  std::cout
      << "bc_solver - program that solves `Bulls and Cows` riddle.\n"
         "\n"
         "Usage: bc_solver [OPTIONS] <COMMAND>\n"
         "\n"
         "Commands:\n"
         "  solve [NUMBER]  - solve riddle against NUMBER. If no NUMBER is "
         "given, \n"
         "                    it is prompted interactively.\n"
         "  guess [ANSWERS] - solve riddle against given ANSWERS (like 1B2C or "
         "0B0C).\n"
         "                    If no ANSWERS are given, they are prompted "
         "interactively.\n"
         "  count <NUMBER_1> [NUMBERS] - count number of bulls and cows "
         "against\n"
         "                    NUMBER_1. If no NUMBERS are given, they are "
         "prompted\n"
         "                    interactively.\n"
         "  series [STATS_OPTIONS] [NUMBER] - play series of games against "
         "given \n"
         "                    NUMBER and output series of guesses and move "
         "number \n"
         "                    stats. If no NUMBER is given, it is prompted \n"
         "                    interactively.\n"
         "\n"
         "OPTIONS are:\n"
         "  -h, --help     - show this text and exit.\n"
         "  -v, --verbose  - make solver log internal state.\n"
         "  -N, --no-cache - do not cache all possible bull and cows answers.\n"
         "  -b, --base <number>  - number of possible digits (default: 10).\n"
         "  -c, --count <number> - number of digits in riddle (default: 4).\n"
         "  -s, --seed <number>  - seed of random number generator (default: "
         "0).\n"
         "\n"
         "STATS_OPTIONS are:\n"
         "  --no-series - do not output solver guesses.\n"
         "  --no-stats  - do not output final stats.\n"
         "  --games <number> - number of games (default: 100) \n";
}

using ArgsList = std::list<std::string>;

bool is_short(std::string &arg) {
  return arg[0] == '-' && arg[1] != '-' && arg[1] == '0';
}

bool remove_option(ArgsList &args, std::string_view opt, char short_opt) {
  for (auto it = args.begin(); it != args.end(); ++it) {
    if (*it == opt) {
      args.erase(it);
      return true;
    }
    if (is_short(*it)) {
      for (auto pc = it->begin() + 1; pc != it->end() && *pc; ++pc) {
        if (*pc == short_opt) {
          it->erase(pc);
          if (*it == "-") {
            args.erase(it);
          }
          return true;
        }
      }
    }
  }
  return false;
}

template <class ArgType>
bool remove_option_with_arg(ArgsList &args, std::string_view opt,
                            char short_opt, ArgType &value, std::string &arg) {
  for (auto it = args.begin(), next = ++args.begin(); next != args.end();
       ++it, ++next) {
    if (*it == opt || is_short(*it) && (*it)[it->size() - 1] == short_opt) {
      arg = *next;
      std::stringstream parser(arg);
      parser >> value;
      if (is_short(*it)) {
        it->pop_back();
        if (*it == "-") {
          args.erase(it);
        }
      } else {
        args.erase(it);
      }
      args.erase(next);
      return static_cast<bool>(parser);
    }
  }
  return true;
}

ArgsList::iterator first_positional(ArgsList &args) {
  for (auto it = args.begin(); it != args.end(); ++it) {
    if (it->at(0) != '-') {
      return it;
    }
  }
  return args.end();
}

void print_bad_message() {
  std::cerr << "See --help for possible options." << std::endl;
}

int main(int argc, char *argv[]) {
  std::list<std::string> args(argv + 1, argv + argc);
  if (remove_option(args, "--help", 'h')) {
    help_message();
    return 0;
  }
  int base = 10, n_digits = 4, seed = 0, n_games = 100;
  std::string arg;
  if (!remove_option_with_arg(args, "--base", 'b', base, arg)) {
    std::cerr << "Expected number as `--base` argument, got: " << arg
              << std::endl;
    print_bad_message();
    return 1;
  }
  if (!remove_option_with_arg(args, "--count", 'c', n_digits, arg)) {
    std::cerr << "Expected number as `--count` argument, got: " << arg
              << std::endl;
    print_bad_message();
    return 1;
  }
  if (!remove_option_with_arg(args, "--seed", 's', seed, arg)) {
    std::cerr << "Expected number as `--seed` argument, got: " << arg
              << std::endl;
    print_bad_message();
    return 1;
  }
  bool is_verbose = remove_option(args, "--verbose", 'v');
  bool use_cache = !remove_option(args, "--no-cache", 'N');

  auto cmd_arg = first_positional(args);
  if (cmd_arg == args.end()) {
    std::cerr << "Expected command." << std::endl;
    print_bad_message();
    return 1;
  }

  if (cmd_arg != args.begin()) {
    std::cerr << "Got unexpected option: " << *args.begin() << std::endl;
    print_bad_message();
    return 1;
  }

  Solver solver(base, n_digits);

  solver.set_verbose(is_verbose);
  solver.seed(seed);

  auto set_up_solver = [use_cache, &args](Solver &solver) {
    solver.use_cache_table(use_cache);
  };

  if (*cmd_arg == "solve") {
    set_up_solver(solver);
    if (++cmd_arg == args.end()) {
      solve_interactive(solver);
      return 0;
    }
    std::stringstream parser(*cmd_arg);
    int number;
    if (parser >> number) {
      solve_one(solver, number);
      return 0;
    }
    std::cerr << "Cannot parse number: " << *cmd_arg << std::endl;
    return 1;
  }

  if (*cmd_arg == "count") {
    if (++cmd_arg == args.end()) {
      std::cerr << "Please, input base number as argument!" << std::endl;
      return 1;
    }
    int base_number;
    std::stringstream parser(*cmd_arg);
    if (!(parser >> base_number)) {
      std::cerr << "Cannot parse base number: " << *cmd_arg << std::endl;
      return 1;
    }
    BCCounter counter(base_number, solver.base(), solver.n_digits());
    int other_number;
    if (++cmd_arg == args.end()) {
      std::cout << "Input number to count bulls and cows!" << std::endl;
      while (!std::cin.eof()) {
        std::cout << "> ";
        if (!(std::cin >> other_number)) {
          if (std::cin.eof()) {
            std::cout << "exiting..." << std::endl;
            return 0;
          }
          std::cin.clear();
          std::cin.ignore(1000, '\n');
          std::cout << "Please, enter " << solver.n_digits() << " digit number!"
                    << std::endl;
          continue;
        }
        auto result = counter.count(other_number);
        std::cout << "Here is " << solver.bulls(result) << " bull(s) and "
                  << solver.cows(result) << " cow(s)!" << std::endl;
        std::cout << "Enter another number (Ctrl-D to exit):" << std::endl;
      }
      return 0;
    }
    for (; cmd_arg != args.end(); ++cmd_arg) {
      parser.str(*cmd_arg);
      parser.clear();
      if (parser >> other_number) {
        auto result = counter.count(other_number);
        std::cout << solver.bulls(result) << 'B' << solver.cows(result) << 'C'
                  << std::endl;
      } else {
        std::cerr << "Cannot parse number: " << *cmd_arg << std::endl;
        return 1;
      }
    }
    return 0;
  }

  if (*cmd_arg == "guess") {
    set_up_solver(solver);
    if (++cmd_arg == args.end()) {
      interactive_guess(solver);
      return 0;
    }
    for (; cmd_arg != args.end(); ++cmd_arg) {
      Solver::result_t result;
      if (!parse_bulls_and_cows(solver, *cmd_arg, result)) {
        return 1;
      }
      auto guess = solver.guess();
      std::cout << std::setfill('0') << std::setw(4) << guess << " - "
                << *cmd_arg << std::endl;
      solver.feedback(guess, result);
    }
    std::cout << std::setfill('0') << std::setw(4) << solver.guess()
              << std::endl;
    return 0;
  }

  if (*cmd_arg == "series") {
    int n_games = 100;
    if (!remove_option_with_arg(args, "--games", 0, n_games, arg)) {
      std::cerr << "Expected number as `--games` argument, got: " << arg
                << std::endl;
      print_bad_message();
      return 1;
    }
    if (n_games < 1) {
      std::cerr << "Number of games (`--games`) must be positive!" << std::endl;
      print_bad_message();
      return 1;
    }
    bool print_series = !remove_option(args, "--no-series", 0);
    bool print_stats = !remove_option(args, "--no-stats", 0);

    set_up_solver(solver);

    if (++cmd_arg == args.end()) {
      std::cout << "Input number to run games against!" << std::endl;
      while (!std::cin.eof()) {
        int number;
        if (std::cout << "> " && !(std::cin >> number)) {
          if (std::cin.eof()) {
            std::cout << "exiting..." << std::endl;
            return 0;
          }
          std::cin.clear();
          std::cin.ignore(1000, '\n');
          std::cerr << "Please, enter valid integer!" << std::endl;
          continue;
        }
        gather_stats(solver, number, n_games, print_series, print_stats);
        std::cout << "\nTry another one! (Ctrl-D to exit)" << std::endl;
      }
      return 0;
    }
    for (; cmd_arg != args.end(); ++cmd_arg) {
      std::stringstream parser(*cmd_arg);
      int number;
      if (!(parser >> number)) {
        std::cerr << "Cannot parse initial number: " << *cmd_arg << std::endl;
        return 1;
      }
      gather_stats(solver, number, n_games, print_series, print_stats);
    }
    return 0;
  }

  std::cout << "Got unknown command: " << *cmd_arg << std::endl;
  print_bad_message();
  return 1;
}
