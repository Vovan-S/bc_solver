#ifndef BC_SOLVER_HPP
#define BC_SOLVER_HPP

#include <cstdint>
#include <random>
#include <vector>

template <class T> struct Range {
  struct Iterator {
    T number;

    Iterator &operator++() {
      ++number;
      return *this;
    }
    bool operator==(const Iterator &other) const {
      return number == other.number;
    }
    bool operator!=(const Iterator &other) const {
      return number != other.number;
    }
    Iterator operator+(int diff) const { return Iterator{number + diff}; }
    Iterator &operator+=(int diff) {
      number += diff;
      return *this;
    }
    int operator-(const Iterator &other) const { return number - other.number; }
    int &operator*() { return number; }
  };

  T min, max;

  Iterator begin() { return Iterator{min}; }
  Iterator end() { return Iterator{max}; }
};

class Solver {
public:
  using guess_t = int;
  using result_t = uint8_t;

private:
  const unsigned int m_base;
  const unsigned int m_n_digits;
  const unsigned int m_max_number = std::pow(m_base, m_n_digits);
  const unsigned int m_max_result = m_n_digits * (m_n_digits + 1) + 1;

  std::vector<result_t> m_table;
  std::vector<bool> m_options;
  std::vector<long> m_sizes;
  int m_valid = m_options.size();

  std::mt19937 m_rng;

  int m_max_print = 25;
  bool m_verbose = false;

  void _report_best(std::vector<int> &best_options, long min_freq);
  void _init_table();
  bool _has_cache() const { return !m_table.empty(); }

public:
  Solver(int base = 10, int n_digits = 4);

  Range<guess_t> all_options() const;
  result_t compare(guess_t a, guess_t b) const;

  int bulls(result_t result) const { return result / (m_n_digits + 1); }
  int cows(result_t result) const { return result % (m_n_digits + 1); }
  result_t to_result(int bulls, int cows) { return bulls * (m_n_digits + 1) + cows; }

  unsigned int base() const { return m_base; }
  unsigned int n_digits() const { return m_n_digits; }

  void seed(int seed) { m_rng.seed(seed); }
  void set_verbose(bool verbose) { m_verbose = verbose; }
  void set_max_print(int max_print) { m_max_print = max_print; }
  void use_cache_table(bool use);

  void reset();

  void feedback(guess_t guess, result_t result);
  guess_t guess();
};

struct BCCounter {
  std::vector<int> this_freqs, other_freqs, bulls_freqs, this_digits;

  BCCounter(Solver::guess_t guess, int base, int n_digits);

  Solver::result_t count(Solver::guess_t other);
};

#endif
