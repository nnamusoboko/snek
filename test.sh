gcc -Wall -Wextra -fsanitize=address -g -I.. tests/munit.c tests/test_snek.c snekobject.c -o .bin/test_runner
.bin/test_runner --no-fork
