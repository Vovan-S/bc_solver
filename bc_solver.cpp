#include "bc_solver.hpp"

#include <algorithm>
#include <cassert>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <ostream>
#include <stdexcept>

const int MAX_RESULT = 100;

void Solver::_report_best(std::vector<int> &best_options, long min_freq) {
  if (!m_verbose) {
    return;
  }
  std::cout << "-- currently possible: " << m_valid << "\n--- ";
  std::cout << std::setfill('0');
  int to_print = std::min(m_valid, m_max_print);
  for (int i : all_options()) {
    if (m_options[i]) {
      std::cout << std::setw(m_n_digits) << i << ' ';
      if (--to_print == 0) {
        if (m_valid > m_max_print) {
          std::cout << "...";
        }
        break;
      }
    }
  }
  std::cout << "\n-- best from possible: " << best_options.size() << "\n--- ";
  if (!best_options.empty()) {
    for (int i = 0; i < std::min(size_t(m_max_print), best_options.size());
         ++i) {
      std::cout << std::setw(m_n_digits) << best_options[i] << ' ';
    }
    if (best_options.size() > m_max_print) {
      std::cout << "...";
    }
  } else {
    to_print = m_max_print;
    for (int i : all_options()) {
      if (m_sizes[i] == min_freq) {
        std::cout << std::setw(m_n_digits) << i << ' ';
        if (--to_print == 0) {
          std::cout << "...";
          break;
        }
      }
    }
  }
  std::cout << std::setfill(' ') << '\n' << std::endl;
}

void Solver::_init_table() {
#pragma omp parallel for
  for (int a : all_options()) {
    BCCounter solver(a, m_base, m_n_digits);
    for (int b : all_options()) {
      m_table[a + b * m_max_number] = solver.count(b);
    }
  }
}

Solver::Solver(int base, int n_digits)
    : m_base(base), m_n_digits(n_digits), m_options(m_max_number, true),
      m_sizes(m_max_number) {
  if (m_max_result >= MAX_RESULT) {
    throw std::invalid_argument("Number of digits is too big");
  }
}

Range<Solver::guess_t> Solver::all_options() const {
  return Range<guess_t>{0, static_cast<int>(m_max_number)};
}

Solver::result_t Solver::compare(guess_t a, guess_t b) const {
  if (_has_cache()) {
    return m_table[a * m_max_number + b];
  }
  BCCounter counter(a, m_base, m_n_digits);
  return counter.count(b);
}

void Solver::use_cache_table(bool use) {
  if (use == _has_cache()) {
    return;
  }
  if (use) {
    m_table.resize(m_max_number * m_max_number);
    _init_table();
  } else {
    m_table.clear();
  }
}

void Solver::reset() {
  std::fill(m_options.begin(), m_options.end(), true);
  m_valid = m_options.size();
}

void Solver::feedback(guess_t guess, result_t result) {
  for (auto b : all_options()) {
    if (m_options[b] && compare(guess, b) != result) {
      m_options[b] = false;
      --m_valid;
    }
  }
}

Solver::guess_t Solver::guess() {
  if (m_valid == 1) {
    return std::find(m_options.begin(), m_options.end(), true) -
           m_options.begin();
  }
  if (m_valid < 1) {
    return -1;
  }
  std::fill(m_sizes.begin(), m_sizes.end(), 0);

#pragma omp parallel for
  for (auto guess : all_options()) {
    // this array is stack allocated, so we set upper bound for its size at
    // build time
    int freqs[MAX_RESULT]{};

    if (_has_cache()) {
      for (guess_t i : all_options()) {
        if (m_options[i]) {
          ++freqs[m_table[guess * m_max_number + i]];
        }
      }
    }
    else {
      BCCounter counter(guess, m_base, m_n_digits);
      for (guess_t i : all_options()) {
        if (m_options[i]) {
          ++freqs[counter.count(i)];
        }
      }
    }
    m_sizes[guess] =
        std::accumulate(freqs, freqs + m_max_result, 0L,
                        [](long acc, int f) { return acc + f * f; });
  }

  auto min_freq_ptr = std::min_element(m_sizes.begin(), m_sizes.end());
  std::vector<int> best_options;
  for (int guess : all_options()) {
    if (m_sizes[guess] == *min_freq_ptr && m_options[guess]) {
      best_options.push_back(guess);
    }
  }

  _report_best(best_options, *min_freq_ptr);

  if (best_options.empty()) {
    return min_freq_ptr - m_sizes.begin();
  }
  if (best_options.size() == 1) {
    return best_options[0];
  }
  std::uniform_int_distribution<int> dist(1, best_options.size());
  return best_options[dist(m_rng) - 1];
}

BCCounter::BCCounter(Solver::guess_t guess, int base, int n_digits)
    : this_freqs(base, 0), other_freqs(base), bulls_freqs(base),
      this_digits(n_digits) {
  for (int &d : this_digits) {
    d = guess % base;
    guess /= base;
    ++this_freqs[d];
  }
}

Solver::result_t BCCounter::count(Solver::guess_t other) {
  std::fill(other_freqs.begin(), other_freqs.end(), 0);
  std::fill(bulls_freqs.begin(), bulls_freqs.end(), 0);
  int n_bulls = 0, n_cows = 0;
  for (int d1 : this_digits) {
    int d2 = other % static_cast<int>(this_freqs.size());
    other /= static_cast<int>(this_freqs.size());
    ++other_freqs[d2];
    if (d1 == d2) {
      ++n_bulls, ++bulls_freqs[d1];
    }
  }
  for (int i = 0; i < this_freqs.size(); ++i) {
    n_cows += std::min(this_freqs[i], other_freqs[i]) - bulls_freqs[i];
  }
  return n_bulls * (this_digits.size() + 1) + n_cows;
}
