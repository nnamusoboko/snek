gcc -Wall -Wextra -fsanitize=address -g -I.. -DUSE_REFCOUNT tests/munit.c tests/test_refcount.c refcount.c -o .bin/test_runner
.bin/test_runner --no-fork
