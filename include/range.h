/* The test whether a number lies in a range. */
#ifndef RANGE_H
#define RANGE_H

/* GUESS: the name; the game only shows the code */
/* min is in the range, max is not */
inline bool isInRange(const int &no, const int &min, const int &max) { return no >= min && no < max; }

#endif
