#include "pch.h"
#include "SkillSelector.h"
int SkillSelector::SelectNext(int previousAttack, bool hasMinion) 
{
	int won = 1;
	int tow = 2;
	int row = previousAttack * tow;
	if (hasMinion) {
		row += won;
	
	}
	int roll = GetRand(99);
	for (int i = 0;i < 3;i++) {

		if(roll<TABLE[row][i])
		{
			return i;
		}
		else {
			roll -= TABLE[row][i];
		}
	}
	return 0;
}