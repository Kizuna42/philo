# Dining philosophers

Run a table of 1–200 philosophers with POSIX threads. Each fork is a mutex.
The first two columns of each event are milliseconds since the shared start
and the philosopher's number, starting at 1.

```sh
make -C philo
./philo/philo 5 800 200 200 3
```

The arguments are the number of philosophers, the deadline between meal
starts, eating time, sleeping time (all times in milliseconds) and an optional
minimum number of completed meals per person. Use positive integers.
Without the meal target the simulation runs until a death or an interruption.

| Try | Watch for |
| --- | --- |
| `./philo/philo 1 100 200 200` | One fork, then a single final death near 100 ms. |
| `./philo/philo 2 100 10000 10000` | A death interrupts the long waits. |
| `./philo/philo 4 800 100 100 3` | All four finish at least three meals. |

## Reading the code

1. [threads.c](philo/src/threads.c) holds the state mutex during startup.
   Once all workers exist, the main thread sets a common clock and monitors
   the table. A failed launch stops and joins the workers already created.
2. [actions.c](philo/src/actions.c) alternates fork order by seat number.
   No worker waits for a fork while holding the state mutex.
3. [monitor.c](philo/src/monitor.c) checks the deadline before a meal can
   reset it. The same mutex protects event output, meal counts and the stop
   decision, so a death ends the log. Timing depends on OS scheduling.

The submitted program lives in `philo/`. The separate `philo_annotated/`
tree preserves an earlier teaching version and can differ from this one.

## Checks

Run `tests/run_tests.sh philo/philo` from the repository root after building.
The suite uses Bash, `timeout` and `stdbuf`. It checks argument errors,
meal counts, the last line at death, prompt exit and sustained activity.
The [CI workflow](.github/workflows/ci.yml) also runs ThreadSanitizer and
Norminette.
