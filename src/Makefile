# all, install, uninstall, clean, dvi, dist, test, gcov_report
TESTPATH = tests
LIBPATH = brick_game/*

LIBFILES = brick_game/*/*.c
GUIFILES = gui/*/*.c

CC = gcc 
CFLAGS = -std=c11 -Wall -Werror -Wextra
NCFLAGS = -lncurses
TFLAGS = -lcheck_pic -pthread -lrt -lsubunit -lm
GFLAGS = -fprofile-arcs -ftest-coverage -lgcov

COVREPORT = venv/bin/gcovr

CLINTER = clang-format
CPLINTER = cppcheck

all: clean install

tetris.a: clean
	$(CC) $(CFLAGS) $(GFLAGS) -c $(LIBFILES) ${TESTPATH}/*.c
	ar rcs tetris.a *.o

dist:
	${CC} ${CFLAGS} ${LIBFILES} ${GUIFILES} ${NCFLAGS} -o tetris

dvi:
	@echo
	@echo "Please manually open src/fsm_diogram.png with your preferred viewer."
	@echo

test: clean tetris.a
	${CC} ${CFLAGS} tetris.a ${NCFLAGS} ${GFLAGS} ${TFLAGS} -o test 
	./test

gcov_report: test
	gcov -o . ${LIBFILES} >/dev/null 2>&1

	python3 -m venv venv
	. venv/bin/activate && pip3 install gcovr

	$(COVREPORT) -r . --html --html-details -o report/index.html --gcov-ignore-parse-errors --exclude-lines-by-pattern '.*assert.*' --exclude ${TESTPATH}/test_runner.c --exclude ${LIBPATH}/fsm.c --exclude ${LIBPATH}/frontend.c --exclude ${LIBPATH}/backend.c --exclude ${LIBPATH}/tetris.c

	open report/index.html

install: dist
	mv ./tetris bin/
	bin/tetris

uninstall:
	rm -rf bin/*

linter_format:
	$(CLINTER) -i *.c *.h */*/*.c */*/*.h

cpplinter:
	$(CPLINTER) *.c *.h */*/*.c */*/*.h

clean: uninstall
	rm -rf *.gcno *.gcda *.gcov test report/* *.o venv

