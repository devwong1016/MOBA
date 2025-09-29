#ifndef NEUTRALS_H
#define NEUTRALS_H

void init_neutrals();
void update_neutrals();
void spawn_neutral(int id, float x, float y);
void damage_neutral(int id, int damage, int attacker_id);

#endif // NEUTRALS_H