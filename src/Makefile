CPP = gcc
CPPFLAGS = -Wall -Wextra -Werror -std=c++20 -lstdc++
DEBUGFLAGS = -O0 -g3 -fno-inline
CPPFLAGS += $(DEBUGFLAGS)
LIB_NAME = s21_matrix_oop.a
SOURCES = $(wildcard s21_*.cpp)
OBJECTS = $(SOURCES:.cpp=.o)
TEST_SOURCES = ./tests/s21_matrix_oop_test.cpp
#TEST_LIBS = -lgtest -lgtest_main -lpthread -lstdc++ -lm
TEST_LIBS = -lpthread -lstdc++ -lm
TEST_LIBS += $(shell pkg-config --cflags --libs gtest)

.PHONY: all test clean rebuild remove $(LIB_NAME)

all : $(LIB_NAME)

clean :
	-rm -f ./tests/*.gcno ./tests/*.gcda ./tests/*.info ./tests/test 
	-rm -f ./*.gcno ./*.gcda ./*.info ./test $(CHECK_FILE:.check=.c)
	-rm -rf ./gcov_report
	-rm -f *.a
	-rm -f $(OBJECTS)  

test : rebuild
#	$(CPP) $(CPPFLAGS) $(SOURCES) $(TEST_SOURCES) -o $@ $(TEST_LIBS)
	$(CPP) --coverage $(DEBUGFLAGS) -g $(SOURCES) $(TEST_SOURCES) $(LFLAGS) -L. $(LIB_NAME) -o ./tests/test $(TEST_LIBS)
	./tests/test

gcov_report: test
	lcov -t "test" -o ./tests/gcov.info -c -d . --rc branch_coverage=1 --ignore-errors mismatch
#	lcov -t "test" -o ./tests/gcov.info -c -d . --rc branch_coverage=3 --rc geninfo_unexecuted_blocks=1 --ignore-errors mismatch
	genhtml -o gcov_report ./tests/gcov.info --rc branch_coverage=1
	open gcov_report/index.html

remove : clean
ifneq ($(strip $(wildcard $(LIB_NAME))),)
	-rm -f $(wildcard $(LIB_NAME))
endif

rebuild : remove all

$(LIB_NAME) : $(OBJECTS)
	ar rcs $(LIB_NAME) $(OBJECTS)
	ranlib $(LIB_NAME)

%.o: %.cpp
	$(CPP) $(CPPFLAGS) -c $< -o $@ 
