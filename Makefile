default: snake

snake: main.c player.c board.c vecs.c
	clang -std=c11 -Wall -pedantic -g $^ displayfull.c -I/usr/include/SDL2 -lSDL2 -o $@ \
	    -fsanitize=undefined

snake_console: main.c player.c board.c vecs.c
	clang -std=c11 -Wall -pedantic -g $^ displayfull.c -DCONSOLE -I/usr/include/SDL2 -lSDL2 -o $@ \
	    -fsanitize=undefined

%: %.c
	clang -Dtest_$@ -std=c11 -Wall -pedantic -g $@.c -o $@ \
	    -fsanitize=undefined -fsanitize=address
