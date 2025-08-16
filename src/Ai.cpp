#include <SDL3/SDL.h>
#include "main.hpp"

Ai *Ai::create(TCODZip &zip)
{
	const auto type = static_cast<AiType>(zip.getInt());
	Ai *ai = nullptr;

	switch (type)
	{
		case PLAYER: ai = new PlayerAi(); break;
		case MONSTER: ai = new MonsterAi(); break;
		case CONFUSED_MONSTER: ai = new ConfusedMonsterAi(0, nullptr); break;
		default: return ai;
	}

	ai->load(zip);

	return ai;
}


void PlayerAi::update(Actor *owner)
{
	if (owner->destructible && owner->destructible->isDead())
		return;

	int dx = 0;
	int dy = 0;

	// todo
	// add other key configs (hjklbyun)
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
			handleActionKey(owner, engine.last_key);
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
	// look for corpses or items
	for (const auto actor: engine.actors) {
		const bool corpse_or_item =
			(actor->destructible && actor->destructible->isDead()) ||
			 actor->pickable;

		if (
			corpse_or_item &&
			actor->x == target_x &&
			actor->y == target_y
		)
			engine.gui->message(LIGHT_GREY, "There's a %s here", actor->name);
	}

	owner->x = target_x;
	owner->y = target_y;
	return true;
}

void PlayerAi::handleActionKey(Actor *owner, const uint32_t sdl_key) const
{
	switch (sdl_key) {
		case SDLK_G: {
			// pickup item
			bool found = false;
			if (owner->ai != this)
			{
				engine.game_status = Engine::NEW_TURN;
				return;
			}
			for (const auto actor: engine.actors) {
				if (
					actor->pickable &&
					actor->x == owner->x &&
					actor->y == owner->y
				) {
					if (actor->pickable->pick(actor, owner)) {
						found = true;
						engine.gui->message(
							LIGHT_GREY,
							"You pick up the %s", actor->name
						);

						break;
					}

					if (!found) {
						found = true;
						engine.gui->message(
							RED,
							"Your inventory is full."
						);
					}
				}
			}

			if (!found) {
				engine.gui->message(
					LIGHT_GREY,
					"There's nothing here that you can pick up."
				);

				engine.game_status = Engine::NEW_TURN;
			}

		}
		break;

		case SDLK_I: {
			// display inventory

			if (const auto actor = chooseFromInventory(owner)) {
				actor->pickable->use(actor, owner);
				engine.game_status = Engine::NEW_TURN;
			}
		}

		break;

		case SDLK_D: {
			// drop Pickable
			if (const auto actor = chooseFromInventory(owner)) {
				actor->pickable->drop(actor, owner);
				engine.game_status = Engine::NEW_TURN;
			}
		}

		break;

		default:break;
	}
}

Actor *PlayerAi::chooseFromInventory(const Actor *owner)
{
	static constexpr int INVENTORY_WIDTH = 50;
	static constexpr int INVENTORY_HEIGHT = 28;

	static tcod::Console inv_console(INVENTORY_WIDTH, INVENTORY_HEIGHT);

	// display the inventory frame
	// print_frame is deprecated
	tcod::print_frame(
		inv_console,
		{0, 0, INVENTORY_WIDTH, INVENTORY_HEIGHT},
		"inventory",
		&CYAN, &BLACK
	);

	// display the items with their keyboard shortcut
	char shortcut = 'a';
	int y = 1;
	for (const auto actor: owner->container->inventory) {
		char buf[64];
		sprintf_s(buf, "(%c) %s", shortcut, actor->name);

		tcod::print(
			inv_console,
			{2, y},
			buf,
			WHITE, BLACK
		);

		y++;
		shortcut++;
	}

	// blit the inventory console on the root console
	tcod::blit(
		g_console, inv_console,
		{0, 0},
		{0, 0, INVENTORY_WIDTH, INVENTORY_HEIGHT}
	);

	// todo
	// should write this result for error handling
	SDL_FlushRenderer(g_context.get_sdl_renderer());
	g_context.present(g_console);

	SDL_Event event;
	bool selecting = true;

	while (selecting) {
		SDL_WaitEvent(&event);

		switch (event.type) {
			case SDL_EVENT_QUIT:
				selecting = false;
				break;

			case SDL_EVENT_KEY_DOWN:
				selecting = false;
				if (event.key.key == SDLK_ESCAPE) {
					break;
				}

				if (event.key.key >= SDLK_A && event.key.key <= SDLK_Z) {
					if (
						const unsigned int index = event.key.key - SDLK_A;
						index < owner->container->inventory.size()
					)
						return owner->container->inventory.at(index);
				}

				return nullptr;

			default:break;
		}
	}

	return nullptr;
}

void PlayerAi::load(TCODZip &zip)
{
}

void PlayerAi::save(TCODZip &zip)
{
	zip.putInt(PLAYER);
}

// how many turns the monster chases the player
// after losing their sight
static constexpr int TRACKING_TURNS = 3;

void MonsterAi::update(Actor *owner)
{
	if (owner->destructible && owner->destructible->isDead())
		return;

	// todo
	// would like a debug util for displaying monster FOV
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
		dx = static_cast<int>(round(static_cast<float>(dx) / distance));
		dy = static_cast<int>(round(static_cast<float>(dy) / distance));

		if (engine.map->canWalk(owner->x + dx, owner->y + dy)) {
			owner->x += dx;
			owner->y += dy;
		}
		else if (engine.map->canWalk(owner->x + step_dx, owner->y))
			owner->x += step_dx;

		else if (engine.map->canWalk(owner->x, owner-> y + step_dy))
			owner->y += step_dy;
	}

	else if (owner->attacker) {
		owner->attacker->attack(owner, engine.player);
	}
}

void MonsterAi::load(TCODZip &zip)
{
	move_count = zip.getInt();
}

void MonsterAi::save(TCODZip &zip)
{
	zip.putInt(MONSTER);
	zip.putInt(move_count);
}

ConfusedMonsterAi::ConfusedMonsterAi(const int n_turns, Ai *oldAi)
	: n_turns(n_turns),
	  oldAi(oldAi)
{
}

void ConfusedMonsterAi::load(TCODZip &zip)
{
	n_turns = zip.getInt();
	oldAi = Ai::create(zip);
}

void ConfusedMonsterAi::save(TCODZip &zip)
{
	zip.putInt(CONFUSED_MONSTER);
	zip.putInt(n_turns);
	oldAi->save(zip);
}



void ConfusedMonsterAi::update(Actor *owner)
{
	TCODRandom *rng = TCODRandom::getInstance();
	const int dx = rng->getInt(-1, 1);
	const int dy = rng->getInt(-1, 1);

	if (dx != 0 || dy != 0) {
		const int dest_x = owner->x + dx;
		const int dest_y = owner->y + dy;

		if (engine.map->canWalk(dest_x, dest_y)) {
			owner->x = dest_x;
			owner->y = dest_y;
		}
		else {
			if (Actor *actor = engine.getActor(dest_x, dest_y))
				owner->attacker->attack(owner, actor);
		}
	}

	n_turns--;

	if (n_turns == 0) {
		owner->ai = oldAi;
		delete this;
	}
}






