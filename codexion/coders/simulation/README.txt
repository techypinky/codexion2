Simulation folder refactor
==========================

This archive contains the refactored contents of the existing simulation folder.
It is based on the two original files supplied in the conversation:
- simulation.c
- coder_moves.c

Files
-----
- simulation.c          starts and joins monitor/coder threads
- coder_routine.c       coder thread routine and one coder cycle
- dongle_actions.c      enqueue/removal of requests and dongle acquisition
- dongle_access.c       dongle availability, pair locking and release
- simulation_wait.c     short condition-variable wait
- coder_moves.c         compile/debug/refactor actions (retained)

Add these declarations to the existing codexion.h, inside CODEXION_H:

    void    short_wait(t_manager *mng);
    int     dongles_available(t_coder *coder, t_manager *mng);
    void    acquire_dongles(t_coder *coder, t_manager *mng);
    void    release_dongles(t_coder *coder, t_manager *mng);

Do not add prototypes for static functions. In particular, enqueue_request,
remove_coder_requests, lock_dongle_pair, unlock_dongle_pair, wait_alone,
run_coder_cycle, finish_coder, start_monitor, create_coder_threads and
join_simulation_threads remain private to their respective .c files.

Add all six .c files to your Makefile source list. If the existing source
paths are relative to the project root and the folder is
coders/simulation, add:

    coders/simulation/simulation.c
    coders/simulation/coder_routine.c
    coders/simulation/dongle_actions.c
    coders/simulation/dongle_access.c
    coders/simulation/simulation_wait.c
    coders/simulation/coder_moves.c

The generated C files passed a syntax-only compile with -Wall -Wextra -Werror
against the declarations used by these sources. This is not a full project
build or runtime test; run make re, Norminette, and your FIFO/EDF tests in
your actual project after integrating.
