#include "combat.h"

#include "collision.h"

void combat_update(ProjectilePool* projectile_pool, EnemyPool* enemy_pool) {
	for (size_t i = 0; i < PROJECTILE_POOL_MAX_PROJECTILES; i++) {
		Projectile* p = &projectile_pool->items[i];
		if (!p->is_active) {
			continue;
		}

		Collider bullet_box = projectile_collider_at(p, p->position);

		for (size_t j = 0; j < ENEMY_POOL_MAX_ENEMIES; j++) {
			Enemy* e = &enemy_pool->items[j];
			if (!e->is_active || e->current_health <= 0.0f) {
				continue;
			}

			Collider enemy_box = enemy_collider_at(e, e->position);
			if (collider_intersects(bullet_box, enemy_box)) {
				e->current_health -= 1.0f;
				projectile_pool_despawn(projectile_pool, p);

				if (e->current_health <= 0.0f) {
					enemy_pool_despawn(enemy_pool, e);
				}
				break;
			}
		}
	}
}
