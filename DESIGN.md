# Pip's Tower

## Concept
A cross between Yahtzee and a monster-catching game with roguelike elements.

## Characters
Main character: Pip
Companion monster: Exi

## Monsters
Each monster is a die.
Most will be six-sided but other kinds will appear later in the game.

Different species will have different characteristics:
* Face value distribution (e.g., all six different, three duplicates)
* Elementality (some species might have different elements on different faces)
* Skill learnset
* Personality type (i.e., behavior logic)
* Stat scaling

Different individuals within the same species will share species characteristics but vary in:
* Level
* Stats (calculated based on level and species stat scaling)
* Face values (e.g., a face's value might change when leveling up)
* Known skills
* Customization (TBD)

Stats:
* HP
* MP
* Attack
* Defense
* Support
* Initiative
* Roll Bonus

Exi is a generic monster with balanced growth that won't ever get any specialized abilities except for one, which it starts with: the ability to temporarily recruit dice from a dungeon.

Recruited monsters never leave the dungeon they were found in.
They may also leave the party early if defeated, for story/lore reasons, or if voluntarily dismissed.
The maximum party size is 5.

Additional monsters might permanently join later in the game.
I haven't decided on this yet.
If they do, they'll probably have restrictions on what kinds of dungeons they can be brought into, and there should be a limit on how many you can bring.

## Skills
Some skills are active, some are innate, and some are passive.

Most skills are beneficial to the user (buffs, healing) and/or detrimental to the target (debuffs, damage).

Active and innate skills generally consume resources. (Details TBD)
Generally, active and innate skills can be used during the same turn, while passive skills are always in effect.

### Active skills
Active skills are things that Pip commands the monster to do, or that enemies will do on their own volition.

Examples:
* Direct attacks
* Support abilities

### Innate skills
Innate skills are things that the monster chooses to do on its own.
Pip cannot control them.
They may be random or trigger when certain conditions are met.

Examples:
* Counterattacks
* Bonus attacks
* Misbehavior

### Passive skills
Passive skills are always in effect.

Examples:
* Elemental resistances
* Weighted rolls

## Gameplay
The high-level gameplay loop starts in a hub world.
Pip enters randomly-generated dungeons, (initially?) only with Exi.
Exi can recruit monsters to help within a dungeon.
After completing or failing a dungeon, Pip and Exi return to the hub world.

### Dungeons
Dungeons consist of one or more randomly generated floors.
The map generation varies based on dungeon characteristics, allowing for each dungeon to have a distinct identity.

Monsters roam within the dungeons in realtime.
Monsters have different personality types and will behave differently on the map.
Aggressive personality types will move toward Pip to attack when they become aware of him.
Fearful personality types will move away unless cornered.
When not using aggressive or fearful behaviors (generally, when not within line of sight of Pip), monsters will have their own behavior.

Coming into contact with a monster initiates combat.

### Combat
Combat is turn-based.

For each turn, monster actions are ordered by an initiative value.
Some monsters may have more than one action per turn.
For those, each action has its own initiative value.

Pip has his own initiative value, determined by Exi's stats.
All monsters on Pip's team perform their attacks on Pip's turn.
Innate abilities that don't trigger in response to other conditions activate on the monster's own initiative value.

When performing an attack or using an active/innate skill, a monster rolls itself to determine the outcome.
Basic attack damage is calculated as:

1 + 10 * (attack + roll * roll bonus) / defense

Skills will have their own formulas.

Pip can perform dice combos with the monsters on his team.
Monsters that are incapacitated or that Pip has instructed to use an active ability do not participate in dice combos.
Each monster that participates in a dice combo uses its basic attack on the same target.
The monster's damage is multiplied by a bonus factor depending on the rolled combo.
(Exact combo list and multipliers TBD.)

### Recruitment

Exi can use its "Recruit" skill on an enemy monster to attempt to persuade it to join your party.

Factors that influence recruitment success:
* Exi's level vs. the target's level
* Target's health
* Target's personality type
* Lore factors (e.g., some monsters may be scripted to always join or never join, or there may be interactions that you can do to influence them)

If you attempt to recruit a monster but already have 5 monsters in your party, you must dismiss one.
