# Makefile provisoire de la partie logique (Amine).
# Le Makefile final du projet (avec SFML) est à la charge de Thibault :
# il suffit d'y ajouter les fichiers de src/modele/.

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2

MODELE_SRCS = $(wildcard src/modele/*.cpp)
TESTS_SRCS  = tests/TestsUnitaires.cpp tests/main_tests.cpp
HEADERS     = $(wildcard src/modele/*.h) tests/TestsUnitaires.h

all: tests_unitaires

tests_unitaires: $(MODELE_SRCS) $(TESTS_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(MODELE_SRCS) $(TESTS_SRCS) -o $@

tests: tests_unitaires
	./tests_unitaires

clean:
	rm -f tests_unitaires

.PHONY: all tests clean
