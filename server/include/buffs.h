#ifndef BUFFS_H
#define BUFFS_H

void grant_buff(int player_id, int type);
int has_buff(int player_id, int type);
void update_buffs();
void init_buffs();

#endif // BUFFS_H 