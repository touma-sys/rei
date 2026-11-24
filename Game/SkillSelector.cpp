#include "pch.h"
#include "SkillSelector.h"
int SkillSelector::SelectNext(int previousAttack, bool hasMinion)
{
	if (previousAttack < 0) {
		return Roll(FIRST_TABLE);
	}

	int row = previousAttack * 2;
	if (hasMinion) {
		row += 1;
	}

	return Roll(TABLE[row]);
}
int SkillSelector::Roll(const int probabilities[3])
{
	int roll = GetRand(99);
	for (int i = 0; i < 3; i++) {
		if (roll < probabilities[i]) {
			return i;
		}
		roll -= probabilities[i];
	}
	
	return 0;
}
