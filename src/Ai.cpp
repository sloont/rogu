#include <SDL3/SDL.h>
#include "main.hpp"

void PlayerAi::update(Actor *owner)
{
	if (owner->destructible && owner->destructible->isDead())
		return;

	int dx = 0;
	int dy = 0;

	switch (engine.last_key) {
		case SDLK_UP:
			dy = -1;
			break;

		case SDLK_DOWN:
			dy = 1;
			break;

		case SDLK_LEFT:
			dx = -1;
			break;

		case SDLK_RIGHT:
			dx = 1;
			break;

		default:
			break;
	}

	if (dx != 0 || dy != 0) {
		engine.game_status = Engine::NEW_TURN;
		if (moveOrAttack(owner, owner->x + dx, owner->y + dy))
			engine.map->computeFov();
	}
}

bool PlayerAi::moveOrAttack(Actor *owner, const int target_x, const int target_y)
{
	if (engine.map->isWall(target_x, target_y))
		return false;

	// look for living actors to attack
	for (const auto actor: engine.actors) {
		if (
			actor->destructible &&
		   !actor->destructible->isDead() &&
			actor->x == target_x &&
			actor->y == target_y

		) {
			owner->attacker->attack(owner, actor);
			return false;
		}
	}
	// look for corpses
	for (const auto actor: engine.actors) {
		if (
			actor->destructible &&
			actor->destructible->isDead() &&
			actor->x == target_x &&
			actor->y == target_y
		)
			engine.gui->message(LIGHT_GREY, "There's a %s here", actor->name);
	}

	owner->x = target_x;
	owner->y = target_y;
	return true;
}

// how many turns the monster chases the player
// after losing their sight
static constexpr int TRACKING_TURNS = 3;

void MonsterAi::update(Actor *owner)
{
	if (owner->destructible && owner->destructible->isDead())
		return;

	if (engine.map->isInFov(owner->x, owner->y))
		// we can see the player. move towards them
		move_count = TRACKING_TURNS;
	else
		move_count--;

	if (move_count > 0)
		moveOrAttack(owner, engine.player->x, engine.player->y);
}

void MonsterAi::moveOrAttack(Actor *owner, const int target_x, const int target_y)
{
	int dx = target_x - owner->x;
	int dy = target_y - owner->y;
	const int step_dx = dx > 0 ? 1 : -1;
	const int step_dy = dy > 0 ? 1 : -1;

	if (
		const float distance = sqrtf(static_cast<float>(dx * dx + dy * dy));
		distance >= 2
	) {
		dx = static_cast<int>(round(dx / distance));
		dy = static_cast<int>(round(dy / distance));

		if (engine.map->canWalk(owner->x + dx, owner->y + dy)) {
			owner->x += dx;
			owner->y += dy;
		}
		else if (engine.map->canWalk(owner->x +step_dx, owner->y))
			owner->x += step_dx;

		else if (engine.map->canWalk(owner->x, owner-> y + step_dy))
			owner->y += step_dy;
	}

	else if (owner->attacker) {
		owner->attacker->attack(owner, engine.player);
	}
}




