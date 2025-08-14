#ifndef AI_HPP
#define AI_HPP

#include "main.hpp"

class Ai
{
public:
	virtual void update(Actor *owner) = 0;
	virtual ~Ai() = default;
};

class PlayerAi final : public Ai
{
public:
	static void handleActionKey(Actor *owner, uint32_t sdl_key);
	void update(Actor *owner) override;

protected:
	static bool moveOrAttack(Actor *owner, int target_x, int target_y);

	static Actor *chooseFromInventory(const Actor *owner);
};

class MonsterAi final : public Ai
{
public:
	void update(Actor *owner) override;

protected:
	int move_count = 0;
	static void moveOrAttack(Actor *owner, int target_x, int target_y);
};

class ConfusedMonsterAi final : public Ai
{
public:
	ConfusedMonsterAi(int n_turns, Ai *oldAi);

	void update(Actor *owner) override;

protected:
	int n_turns;
	Ai *oldAi;
};

#endif //AI_HPP
