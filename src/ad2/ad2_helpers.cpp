#include "ad2_helpers.h"

#include "ad2.h"
#include "ad2_addresses.h"

bool ad2::helpers::CanForceNextRound()
{
	if (GameLayer* gameLayer = addresses::getGameLayer())
	{
		return gameLayer->isInPlay;
	}

	return false;
}

bool ad2::helpers::TryForceNextRound()
{
	GameLayer* gameLayer = addresses::getGameLayer();
	if (gameLayer && gameLayer->isInPlay)
	{
		addresses::decideRoundEnd(addresses::getVersusModeManager(), true);
		return gameLayer->isInPlay;
	}

	return false;
}
