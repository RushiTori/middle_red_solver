#ifndef SOLVER_H
#define SOLVER_H

#include "Dict.h"

typedef struct Solver {
	size_t guessCount;
	WordArray* dict;
	Word hint;
	size_t expectedLen;
} Solver;

bool SolverInit(Solver* solver, int argc, char** argv);

void SolverFree(Solver* solver);

void SolverPrintAllGuesses(Solver* solver);

#endif	// SOLVER_H
