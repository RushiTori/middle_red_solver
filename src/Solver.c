#include "Solver.h"

static int CompWordLen(const void* a, const void* b) {
	const Word* lhs = (const Word*)a;
	const Word* rhs = (const Word*)b;
	if (rhs->len > lhs->len) return -1;
	if (rhs->len < lhs->len) return 1;
	return 0;
}

static bool EraseImpossibleWords(Solver* solver) {
	size_t eraseCount = 0;
	for (size_t i = 0; i < solver->dict->size; i++) {
		Word* currWord = solver->dict->data + i;

		bool shouldErase = false;
		if (currWord->len != solver->expectedLen) shouldErase = true;

		if (!shouldErase) {
			if (!CharCountTableCanFit(&(solver->hint.charTable), &(currWord->charTable))) shouldErase = true;
		}

		if (!shouldErase) continue;
		currWord->len = 0;
		eraseCount++;
	}

	WordArraySort(solver->dict, CompWordLen);

	if (!WordArrayEraseAll(solver->dict, 0, eraseCount)) return false;

	return (solver->dict->size > 0);
}

#define FailedSolverInit(str, ...)                  \
	{                                               \
		LogMessage(str __VA_OPT__(, ) __VA_ARGS__); \
		SolverFree(solver);                         \
		return false;                               \
	}

bool SolverInit(Solver* solver, int argc, char** argv) {
	if (argc < 3) {
		LogMessage("Not enough args\n");
		LogMessage("Usage: %s input_string out_len\n", *argv);
		LogMessage("Example usage: %s \"me\" \"11\"\n", *argv);
		return false;
	}

	solver->dict = ReadDict("ressources/dict.txt");
	if (!solver->dict) FailedSolverInit(" ");

	size_t realHintLen = strlen(argv[1]);
	if (realHintLen > MAX_WORD_LEN) {
		FailedSolverInit("Exiting program : \"%s\" (HINT_TOO_LONG: max=%d, curr=%zu)\n", argv[1], MAX_WORD_LEN, realHintLen);
	}

	solver->hint = (Word){0};

	for (size_t i = 0; i < realHintLen; i++) {
		if (isspace(argv[1][i])) {
			FailedSolverInit("Exiting program : solver only handles single words\n");
		}

		solver->hint.data[i] = argv[1][i];
		solver->hint.charTable.counts[(size_t)argv[1][i]]++;
	}
	solver->hint.len = realHintLen;

	solver->expectedLen = strtoull(argv[2], NULL, 10);
	if (solver->expectedLen > MAX_WORD_LEN) {
		FailedSolverInit("Exiting program : \"%s\" (HINT_TOO_LONG: max=%d, curr=%zu)\n", argv[2], MAX_WORD_LEN, solver->expectedLen);
	}

	if (solver->expectedLen >= solver->hint.len) {
		LogMessage("Exiting program : Impossible to solve (output length isn't less than input length).\n");
		SolverFree(solver);
		return false;
	}

	if (!EraseImpossibleWords(solver)) FailedSolverInit("Exiting program : Impossible to solve with current dictionary.\n");
	return true;
}

void SolverFree(Solver* solver) { WordArrayFree(solver->dict); }

static bool CheckLettersInOrder(const Word* words, const Word* letters) {
	size_t lettersIdx = 0;

	for (size_t i = 0; i < words->len; i++) {
		if (words->data[i] == letters->data[lettersIdx]) lettersIdx++;
	}

	return (lettersIdx == letters->len);
}

void SolverPrintAllGuesses(Solver* solver) {
	solver->guessCount = 0;

	for (size_t i = 0; i < solver->dict->size; i++) {
		const Word* word = solver->dict->data + i;

		if (!CheckLettersInOrder(&(solver->hint), word)) continue;

		printf("Guess #%zu: \"%.*s\"\n", ++solver->guessCount, word->len, word->data);
	}

	if (!solver->guessCount) {
		printf("Unable to solve...\n");
	} else {
		printf("Found %zu guesses !\n", solver->guessCount);
	}
}
