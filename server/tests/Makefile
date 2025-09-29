CC=gcc
CFLAGS=-I../include -I../modules -g -Wall

TESTS = test_ai test_all test_minion test_player test_ranked test_turret test_vision

all: $(TESTS)

test_ai: test_ai.c ../modules/ai.h ../include/player.h ../modules/player.c
	$(CC) $(CFLAGS) -o test_ai test_ai.c ../modules/ai.c ../modules/player.c

test_all: test_all.c
	$(CC) $(CFLAGS) -o test_all test_all.c

test_minion: test_minion.c ../modules/ai.h
	$(CC) $(CFLAGS) -o test_minion test_minion.c ../modules/ai.c

test_player: test_player.c ../include/player.h ../modules/player.c
	$(CC) $(CFLAGS) -o test_player test_player.c ../modules/player.c

test_turret: test_turret.c ../modules/ai.h
	$(CC) $(CFLAGS) -o test_turret test_turret.c ../modules/ai.c

test_vision: test_vision.c ../include/player.h ../modules/game.h ../modules/player.c ../modules/ai.c
	$(CC) $(CFLAGS) -o test_vision test_vision.c ../modules/game.c ../modules/player.c ../modules/ai.c

test_ranked: test_ranked.c ../include/matchmaking.h ../modules/matchmaking.c ../include/player.h ../modules/player.c ../include/game.h ../modules/game.c
	$(CC) $(CFLAGS) -o test_ranked test_ranked.c ../modules/matchmaking.c ../modules/player.c ../modules/game.c

clean:
	rm -f $(TESTS) 