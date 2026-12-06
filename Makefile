# Jeu de la vie - POO C++
# make            : compile avec SFML (mode console + graphique)
# make sans-gui   : compile sans SFML (mode console uniquement)
# make tests      : compile puis exécute les tests unitaires
# make clean

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
CXXFLAGS += -Iinclude
LDLIBS_SFML = -lsfml-graphics -lsfml-window -lsfml-system

CIBLE = jeu_de_la_vie
SRCS_GUI = src/ExecuteurGraphique.cpp src/AfficheurGrille.cpp
SRCS_ALL = $(wildcard src/*.cpp)
SRCS_BASE = $(filter-out $(SRCS_GUI),$(SRCS_ALL))

all: $(CIBLE)

$(CIBLE): $(SRCS_ALL) $(wildcard include/*.hpp)
	$(CXX) $(CXXFLAGS) $(SRCS_ALL) -o $@ $(LDLIBS_SFML)

sans-gui: $(SRCS_BASE) $(wildcard include/*.hpp)
	$(CXX) $(CXXFLAGS) -DSANS_SFML $(SRCS_BASE) -o $(CIBLE)

tests: all
	./$(CIBLE) --tests

clean:
	rm -f $(CIBLE)
	rm -rf *_out

.PHONY: all sans-gui tests clean
