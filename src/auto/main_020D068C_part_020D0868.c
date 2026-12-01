/* Split from main_020D068C.c; original range 0x020D0868–0x020D0A08. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 bytes[14]; } D068CUnit;
extern s32 *gCurrentMap;
static inline s32 D068CIndex(void *p) { s32 n; if(p) n=((s32)p-(*gCurrentMap+0x59a4))/14; else n=0; return n; }
static inline s32 D068COwner(void *p) { if(p) return (D068CIndex(p)>>6)+1; return 0; }
typedef struct { unsigned char value:6; } D068CBits;
typedef struct { u8 kind:6;u8 team:2; } D11F4Bits;
static inline void D11F4Set(void *p,u8 team){((D11F4Bits *)p)->team=team;}
void RollDamageVariance(M2C_UNK);
static inline u32 D068CLow(void *p) { return M2C_FIELD(p,D068CBits*,0).value; }
static inline u32 D068CFlag(void *p) { return M2C_FIELD(p,u16*,4)&32; }
s32 CalculateUnitDamage();
static inline s32 D068CCall(M2C_UNK a,void *p,s32 c) {
 u32 low,flag;
 flag=D068CFlag(p); low=D068CLow(p);
 return CalculateUnitDamage(a,low,c,flag);
}
static inline void D068CApply(void *p) {
 if(M2C_FIELD(p,s16*,0x14)==0)return;
 M2C_FIELD(p,s16*,0x14)+=((s32 (*)(M2C_UNK))RollDamageVariance)(M2C_FIELD(p,M2C_UNK*,0));
}
void RollDamageVariance(M2C_UNK);
void AddDamageVariance(void *,s32);

void InitBattleUnit(void *p,s16 index);

#pragma opt_propagation off
/* Resolves one side's strike in a battle: picks the best usable weapon for the
 * range (secondary when it can hit, otherwise primary while it has ammo),
 * computes the damage against the opponent's kind and records the chosen weapon
 * and its damage on the participant.  Returns without a strike if none can hit. */
void ResolveUnitAttack(BattleUnit *a, BattleMapUnit **b, s32 distance, s32 isAggressor) {
    s32 GetUnitAttackRangeMax(void *);
    s32 GetWeaponDamagePercent();
    s32 GetUnitAttackPower();
    extern u8 gUnitKindStats[];
    register u16 primaryDamage = 0;
    register u16 secondaryDamage;
    register s16 secondaryPercent;
    register u8 *stats = gUnitKindStats + ((D068CBits *)a->unit)->value * UNIT_KIND_STATS_SIZE;
    secondaryDamage = 0;
    secondaryPercent = 0;
    a->attackPower = GetUnitAttackPower(a->unit);
    if (distance == 1) {
        void *target = *b;
        u32 attackerKind, targetKind, targetFlags;
        attackerKind = D068CLow(a->unit);
        targetKind = D068CLow(target);
        targetFlags = D068CFlag(target);
        secondaryPercent = GetWeaponDamagePercent(attackerKind, targetKind, 1, targetFlags);
        if (secondaryPercent) {
            void *target = *b;
            u8 targetByte = M2C_FIELD(target, u8 *, 0);
            u32 shifted = (u32)targetByte << 26;
            u32 targetFlags = D068CFlag(target);
            u32 targetKind = shifted >> 26;
            secondaryDamage = (u16)CalculateUnitDamage(a->unit, targetKind, 1, targetFlags);
        }
        if (stats[UNIT_KIND_STATS_MIN_RANGE] == 1) {
            void *attackerUnit = a->unit;
            if ((u32)(M2C_FIELD(attackerUnit, u16 *, 6) << 21) >> 28) {
                void *target = *b;
                u8 targetByte = M2C_FIELD(target, u8 *, 0);
                u32 shifted = (u32)targetByte << 26;
                u32 targetFlags = D068CFlag(target);
                u32 targetKind = shifted >> 26;
                primaryDamage = (u16)CalculateUnitDamage(attackerUnit, targetKind, 0, targetFlags);
            }
        }
    } else if (stats[UNIT_KIND_STATS_MIN_RANGE] <= distance && distance <= GetUnitAttackRangeMax(a->unit)) {
        void *attackerUnit = a->unit;
        if (((u32)(M2C_FIELD(attackerUnit, u16 *, 6) << 21) >> 28) && isAggressor == 1) {
            void *target = *b;
            u8 targetByte = M2C_FIELD(target, u8 *, 0);
            u32 shifted = (u32)targetByte << 26;
            u32 targetFlags = D068CFlag(target);
            u32 targetKind = shifted >> 26;
            primaryDamage = (u16)CalculateUnitDamage(attackerUnit, targetKind, 0, targetFlags);
        }
    }
    if (primaryDamage <= secondaryDamage) {
        if (!secondaryPercent) return;
        a->weapon = BATTLE_WEAPON_SECONDARY;
        a->weaponDamage = secondaryDamage;
        return;
    }
    a->weapon = BATTLE_WEAPON_PRIMARY;
    a->weaponDamage = primaryDamage;
    a->ammo -= 1;
}
#pragma opt_propagation reset
s32 func_020d0a08(M2C_UNK arg0,void *arg1);
#pragma opt_common_subs reset
/* Whether `unit` can inflict damage on a target of `targetKind`: its primary
 * weapon strikes (when the unit can fire it) or its secondary weapon has a
 * nonzero damage percentage. */
s32 CanUnitDamageKind(u8 *unit, M2C_UNK targetKind);

/* Applies one battle side's chosen weapon damage: scale its attack power by the
   unit's health level, copy the weapon damage into the damage total, add the
   defender's bonus percentage and the random variance, then clamp it to zero. */
void ApplyBattleDamage(BattleUnit *side, s32 isDefender, M2C_UNK addVariance);

#pragma opt_cond_exec off
/* Add a random damage variance to a battle participant's damage total, unless
 * the map's rules turn variance off (bit 0x800 of MAPDATA_RULES) or the caller
 * asked for none; a participant that already deals no damage is left alone. */
void AddDamageVariance(void *participant, s32 addVariance);
#pragma opt_cond_exec reset
/* Roll the damage-variance (luck) roll for a battle participant: a random value
 * between the unit's minimum luck and its maximum luck (its luck bonus plus 10),
 * left in r0 as the damage the hit adds or subtracts. */
void RollDamageVariance(M2C_UNK unit);

/* Settle one side's counter hit on the other battle participant: scale the
 * source's recorded damage by its health level, express it against the target's
 * attack power (capped at 999) and drop the target's health by the source's share. */
void ApplyCounterHit(void *target, void *source);

/* Applies the two damage totals of a round in which the first side strikes and
 * the other counters: scale the striker's damage by its health level and settle
 * its hit, then scale the other side's damage by the health it has left after
 * that hit and settle its counter. */
void ApplyCounterDamage(BattleUnit *striker, BattleUnit *counter);

/* Settles a fight in which both participants are at or below 0 HP: the side with
 * the higher remaining HP survives with 1, otherwise negative HP is clamped to 0. */
void ResolveBattleTie(BattleUnit *attacker, BattleUnit *defender);

/* CO damage bonus for a player as it decides the order of a battle exchange:
 * Days of Ruin's COs grant none, so this is always 0.  `player` is unused. */
s32 GetDamageBonus(s32 player);

/* Moves the attacker onto `destination`, then resolves one exchange of blows
 * between it and the defender: loads both battle participants, measures their
 * distance, works out and applies each side's damage (counter included), picks
 * the survivor, and finally puts the attacker back where it stood. */
void RunBattle(s16 attacker,s16 defender,s16 *destination);

/* Credits the funds of a battle participant's owner for the HP its unit lost:
 * the difference between the map unit's pre-battle health level and the
 * participant's remaining health level is added as unit value. */
void AwardBattleDamageValue(BattleUnit *participant);

/* Writes a battle participant's displayed HP and ammo back to its unit record,
 * then picks how the unit reacts: at 0 HP it plays the collapse animation; when
 * the other side still has HP and animations are on it counters, using the
 * merge/counter pose (7) against transports (kinds 1-3) and the plain counter
 * pose (6) otherwise. */
void ApplyBattleParticipantResult(s32 participant, s32 opponent);

/* Records the destruction of a unit for the records screen: adds one to the
   per-kind destroyed-unit counter (kind + RECORD_UNIT_KIND_BASE) and recurses
   into the units this one was carrying. */
void RecordDestroyedUnit(u8 *unit);

/* Resolves a fight after damage has been applied to both battle participants:
 * for each side that dropped to 0 HP it credits the opponent and notifies the
 * unit's owner, then writes back the surviving HP and runs the destruction
 * effect, and finally plays the impact sound if a side's HP changed. */
void ApplyBattleResult(void);

/* Commit the attacker's side of the current battle: write its remaining HP and
 * ammo back to its unit record and explode the unit when it was destroyed. */
void ApplyAttackerBattleResult(void);

