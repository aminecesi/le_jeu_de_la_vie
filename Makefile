# Makefile du projet : programme complet (SFML) et tests unitaires seuls.
CXX       ?= g++
CXXFLAGS  ?= -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2
SFML_LIBS  = -lsfml-graphics -lsfml-window -lsfml-system

MODELE_SRCS = $(wildcard src/modele/*.cpp)
IO_SRCS     = $(wildcard src/io/*.cpp)
TESTS_LIB   = tests/TestsUnitaires.cpp

all: jeu_de_la_vie

# Programme complet : modèle + entrées/sorties + tests (option --tests)
jeu_de_la_vie: src/main.cpp $(MODELE_SRCS) $(IO_SRCS) $(TESTS_LIB)
	$(CXX) $(CXXFLAGS) -DAVEC_SFML $^ -o $@ $(SFML_LIBS)

# Tests unitaires seuls : ne nécessitent pas SFML
tests_unitaires: tests/main_tests.cpp $(MODELE_SRCS) $(TESTS_LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

tests: tests_unitaires
	./tests_unitaires

clean:
	rm -f jeu_de_la_vie tests_unitaires

.PHONY: all tests clean
