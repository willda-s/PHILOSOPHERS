*This project has been created as part of the 42 curriculum by willda-s.*

# Philosophers

## Description

Philosophers is the dining philosophers problem, solved in C with POSIX
threads and mutexes. Philosophers sit around a table with one fork between
each pair of neighbours. To eat, a philosopher needs both forks; then they
sleep, then think. The simulation stops as soon as one of them starves, or
once each has eaten a given number of times.

- **One thread per philosopher**, plus a **supervisor thread** that watches
  the time since each philosopher's last meal and stops the simulation when
  one dies.
- **One mutex per fork**, and dedicated mutexes for shared state (meal times,
  death flag), so no data is read and written at the same time.
- **Deadlock prevention**: odd philosophers start with a short delay, so
  neighbours do not all grab their first fork at once.
- **Precise timing**: sleeping is done in short steps that check whether the
  simulation has ended, so a death is reported within a few milliseconds.

## Instructions

### Build

```sh
cd philo
make
```

Built and tested with clang (`cc` on 42 machines). GCC 14 and newer reject a
warning that clang accepts: use `make CC=clang` there.

### Run

```sh
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

Times are in milliseconds. Examples:

```sh
./philo 5 800 200 200       # nobody should die
./philo 4 310 200 100       # a philosopher dies
./philo 5 800 200 200 7     # stops once everyone has eaten 7 times
```

Each state change is printed as `timestamp_in_ms philosopher_id action`.

## Resources

- [Dining philosophers problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX threads programming (LLNL)](https://hpc-tutorials.llnl.gov/posix/)
