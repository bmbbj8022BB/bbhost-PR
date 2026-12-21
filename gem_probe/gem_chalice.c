/* gem_chalice 0.3.10: the family roll's curse chance now depends on the gem level (17+ 100%, 12-16 50%, below 25%; the player's numbers). 0.3.9: after a roll, "[OOS]" is shown in front of the Shape row when the shape drawn is not the design's main shape, and "[OOE]" in front of an effect row (main / other) whose effect comes from outside the chalice's groups, where "[Locked]" is shown. The marks stay while the gem is as the roll left it. */
/* gem_chalice 0.3.8 (pre-release review): (1) the 27 fixed-effect designs (7-digit effects = Caryll runes) are no longer in the roll: a roll could turn a blood gem into a rune-effect gem. (2) a gem whose level the chosen chalice cannot make now says so (it said "locked effects"). (3) the cost_on option key exists only in the debug build. */
/* gem_chalice 0.3.7: boosts reworked. "Boost option change" (odds_up): in a slot that has both inside-group and outside-group effect candidates, the outside share is raised to at least OOE_TARGET_PCT (30) %, not x5 (x5 did almost nothing where all candidates sit on one side). NEW checkbox "Boost shape change" (shape_up): the shapes other than the heaviest are raised to at least OOS_TARGET_PCT (20) % together. Both targets are #defines; a share already above the target is left as it is. */
/* gem_chalice 0.3.6: language follows the game (Korean game = Korean, any other = English): page titles are English in the table (the host's Korean text covers a Korean game), and the effect family key also strips English "Up / Down". */
/* gem_menu 0.11.21: the Shift+Alt+F11 roll-cost hotkey is compiled only with -DGEM_DEBUG_HOTKEY (debug build). The normal build has no hotkey: the cost is always on. */
/* gem_chalice 0.3.5: the chosen chalice is in the title of the gem list and gem pages. */
/* gem_chalice 0.3.4: first page = four chalice rows, press one to open the gem list; the cost row is back under the effects. */
/* gem_chalice 0.3.3: roll button + cost are the top rows of the gem page; the chalice choice moved to the gem list page. */
/* gem_chalice 0.3.2 (syntax-checked only, untested in game): no chalice type picked = refused with a message; a gem with a rune effect = refused with a message, nothing paid. */
/* gem_chalice 0.3.1 (UNCOMPILED, untested in game): circle / droplet gems roll in the chosen family's pool too (circle-only / droplet-only designs are part of the pool; the old shape does not matter without the shape lock). 0.3:: four chalice families in the menu, one pool each (shapes + effects + curse variants of all member chalices); the 27 fixed-effect designs are used (fxid). From 0.2: */
/* gem_chalice 0.2 (pools = everything the chalice can produce, curse only for 6409; from 0.1, gem_menu 0.11.21): a "Chalice" choice row on the gem page. With a chalice picked, the template pool is that chalice's own gem designs (chest counts from the game's map files, see k_gpool), only its profile (doping row, effect groups, curse) is used, and the roll follows it. With "All chalices" nothing changes from gem_menu 0.11.21. Circle / droplet gems keep their rules (only the profile is limited). Untested in game. */
/* gem_menu 0.11.20: CLEAN-UP, no change to how a roll is drawn. Removed: the fixed chance table of the F10 card (g_prob, i_p1..i_p6: numbers of the pre-0.11.17 method), the "ODDS ..." log lines (log_odds, k_chal), CURSE_CHANCE / want_curse (computed, never used). Text of "odds_up": "Off: odds computed from the game's files". Comments of versions before 0.11.0 below describe retired models (3 effects always, CURSE_CHANCE, decay, "outside ~2-3%"): history only. */
/* gem_menu 0.11.19: ROLL COST BY LEVEL BAND (the gem's current level): 18-20 = 20000 echoes + 1 Blood Stone Chunk + 2 insight; 15-17 = 10000 + 5 Twin Shards + 1 insight; 13-14 = 1000 + 3 Shards; 12 and below = 1000 echoes only, no materials. The old level-20 tier is gone. */
/* gem_menu 0.11.18: BASE SHAPE. The pool shape (radial / triangle / chipped) is remembered per gem: when OOS turns a radial gem into a triangle, the next roll still uses the radial pool (and can come back to radial), not the triangle one. The base is reset when another gem is picked or the shape was changed by anything else (the shape menu). Log: \"BASE shape ... kept\". */
/* gem_menu 0.11.17b: LEVEL STAYS IN ITS BAND. A template that names its effect with a fixed level (type-1 slot, e.g. 124000 = 126201, level 1) was drawn into normal rolls and dropped a Lv17 gem to level 1, after which every roll stayed in band 5-7. Such a row is now used only when its fixed level lies inside the gem's own band (checked for the plain row and its curse variant). The wear-out (decay) feature is not in the code; only its history comments remain. */
/* gem_menu 0.11.17: SHAPE FIRST. The roll no longer starts from any template + chalice: a gem of a given shape (radial / triangle / chipped) is rolled only from templates and chalices that give that shape a weight, each weighed by its drop chance x how likely the game is to make that shape from it. Then OOS (the shape redrawn from the chosen chalice's weights) and OOE happen inside that pool. Circle / droplet gems are unchanged. New log line per roll: \"gem_chalice: SHAPE pool ...\". */
/* gem_menu 0.11.16: LOG ONLY. The OOE line now counts in / none (no group) / out (another chalice's group) separately for main, other and curse; before, the curse and every no-group effect were counted as outside, which inflated the number. The odds themselves are unchanged. */
/* gem_menu 0.11.15: the boost no longer touches the shape (it only weighs option change, OOE, x5). New log line per roll: "OOE n of m rolled effects outside the chalice's groups". */
/* gem_menu 0.11.14: the roll-cost hotkey is Shift+Alt+F11 (was Shift+G). */
/* gem_menu 0.11.13: no checkbox for the roll cost: the hotkey Shift+G switches it on / off (a banner says which; it is on at every start). */
/* gem_menu 0.11.12: the checkbox "Rolls cost materials" (key cost_on, default on) is back: off = rolls are free (nothing is taken, the cost rows say "off"). Needs ko_dict entries for the new label and help. */
/* gem_menu 0.11.11: popups (show_message) are English again: the host banner font has no Korean glyphs, a Korean popup showed only its ASCII parentheses. Rows and dialogs stay in the game language. */
/* gem_menu 0.11.10: checkbox "Boost shape change and option change" (key odds_up, default off): shape change (OOS: every shape but the heaviest) and option change (OOE: effect candidates outside the chalice's groups) weigh x5 (ODD_BOOST). The cost stays the normal table. */
/* gem_menu 0.11.9: (1) the author is set (the launcher card shows it). (2) the switch "Rolls cost materials" is gone: a roll always costs. (3) the wear-out feature (slider "Rolls before a gem wears out", DECAY) is removed completely. (4) the chance and cost tables are HEADING rows: BB_OPT_INFO rows show only on an in-game menu page, so they never appeared on the launcher card. */
/* gem_menu 0.11.2: SECOND_OTHER switch (default 0 = off). The files say the plain 52xxx / 53xxx rows have main + two "other" slots, but the player has never seen a gem with main + two other effects (only main + other + curse), so the second other slot is NOT rolled until a test shows otherwise: set SECOND_OTHER 1 to roll it. */
/* gem_menu 0.11.1: FIX from the 0.11.0 log (natural templates 423, 25% of the drop weight missing): the game's plain 52xxx / 53xxx rows have main + TWO "other" slots (direction 1 twice; the curse variant turns the second into the curse, direction 101), and 0.11.0 threw them out as "duplicate role". A template can now carry a second other slot (Tpl.n2): a plain gem gets main + two other effects, a curse-chalice gem main + other + curse. Lock "Effect 2" keeps the first other; the second other is always rolled. */
/* gem_menu 0.11.0 (TEST BUILD, untested in game): THE DICE FOLLOW ONE CHALICE. (1) A roll picks ONE chalice profile (13 groups of the game's 25 chalices; doping row = level window + shape multipliers, effect groups, curse yes/no all come from that one chalice, weights = how often the chalice is placed in the drop tables, 0 counted as 1: an ESTIMATE, the outside-dungeon odds are not in the files). (2) THE CURSE is decided by the chalice, not by a chance: chalices 6401/6409/6500/6520/6530 use the game's "+1,000,000" curse variant of the template (always a curse), the others the plain template (no curse; ~1.3% of templates carry a curse slot of their own). The old 10/30/60/90% rule is gone. (3) TEMPLATE POOL = the templates of the drop tables (ItemLotParam kind 8, GemGenParam ids below 1,000,000: the 5xxxx family etc.) weighted by their drop chance only (no uniform half). Dev/test rows (ids under 100, 980000+) are left out (inference: they look like test rows). (4) CIRCLE / DROPLET: a circle gem is rolled only among the game's circle-only templates, a droplet gem only among the droplet-only templates (one effect, no other effect, no curse: that is how the game defines them); a normal gem never becomes a circle; a normal gem gets the droplet shape at the game's own chance (template weight 1 x doping 1, about 1.4%). (5) Level band 1-4 removed (a lower gem rolls in 5-7). LEVEL_FLOOR removed. Edit chalices are NOT covered. */
/* gem_menu 0.10.34: LOG ONLY. After the drop-table scan it logs the gem item ids in ItemLotParam by tier (id / 1,000,000: 0 plain, 1 curse, 2 strong curse) with the number of ids and the summed chances ("gem_chalice: LOTTIER ..."), to see whether the game's own curse share is in the drop tables. (eboot, 1.09: the gem's own item id is built at 0x1a8d6a0 from the shape (base 1/2/3/4/5/6 million), +100000 when one of its effects has flag bit 0 in GemeffectParam +0x14, plus lookups; no curse chance constant was found in 0x1a845xx-0x1a8dbxx.) */
/* gem_menu 0.10.43: ROLLS FOLLOW THE GEM'S SHAPE. Unless the shape is locked, a roll only uses doping rows whose strongest shape (template shape weight x row multiplier) is the gem's current shape, so a radial gem mostly stays radial (other shape about 2%); a circle/droplet gem has no such row and rolls as before (random row). Not tested in game. */
/* gem_menu 0.10.42: menu text only: odd main effect about 39%, odd 2nd effect about 8% (0.10.41 MODIFYRAW confirmed the game's rule: GemDropModifyParam row 1000+group has the pair (group id, x100); the odds come from log_odds). */
/* gem_menu 0.10.41: LOG ONLY. MODIFYRAW: the raw words +0x38..+0x57 of each GemDropModifyParam row (the four (key, multiplier) pairs; floats print their key as -nan). */
/* gem_menu 0.10.40: (1) SHAPE LOCK now fits the pool: with the shape locked, natural_roll only uses templates (and doping rows) that give that shape a weight, so a locked shape and locked effects can no longer make a gem the game would not. (2) MODIFYFULL log: every float of each GemDropModifyParam row (to find the x100 group weight). (3) menu text: other shape about 3.2%. 0.10.39: ODDS split in/none/off. */
/* gem_menu 0.10.38: LOG ONLY. First roll logs the exact OOS / OOE odds from the loaded tables ("gem_chalice: ODDS ..."). */
/* gem_menu 0.10.37: the "Change shape to" / "Change shape" rows are REMOVED from the gem page (the shape can only be rerolled with the dice, or locked). */
/* gem_menu 0.10.36: SWITCH "Rolls cost materials" (key cost_on, on the plugin screen F10, default on). Off = a roll is free: nothing is checked or taken, the cost rows say "off". */
/* gem_menu 0.10.35: LOG ONLY. Logs the GemDropModifyParam rows ("gem_chalice: MODIFY ...": per-slot manifest multipliers +0x58..+0x6c, +0x70), the curse-chance candidate found in the eboot roll. */
/* gem_menu 0.10.33: LOG ONLY, changes no behaviour. build_tpl now logs, once, every accepted GemGenParam template's slots (type, param, manifestRate, negativizeRate as the raw int and as a float) and then a count of the distinct negativizeRate values of the curse slots ("gem_chalice: TPLNEG ..."), to see whether the game's own curse chance is a table value (negativizeRate) before reading the eboot. */
/* gem_menu 0.10.32: (1) the level band is in the Level row's label, "(18-20) 레벨" (no band row). (2) ONE cost row under "Roll the dice": "소비재화 / Cost" with a short value ("20,000 / 덩어리 1 / 계몽 5") and the full amounts in its help line (one sentence, the host cuts about 68 characters). (3) Korean material names are the game's own: 혈석의 파편, 혈석의 쌍둥이 파편, 혈석의 덩어리, 핏바위. */
/* gem_menu 0.10.31: the cost is now ROWS on the gem page above "Roll the dice" (level band, then one "* name -N" row per cost with "before -> after" in the value column, "[NOT ENOUGH]" when short). The host shows only the FIRST SENTENCE of a row's help (header: line help, about 68 characters), so the 0.10.29/30 multi-line dialog text was cut after its first sentence; the roll row's help (= the dialog text) is now ONE short sentence with the cost, no line breaks. Untested in game. */
/* gem_menu 0.10.30: TWO LANGUAGES. The rows built while the game runs (gem list, gem page, the "Roll the dice?" dialog) follow the game's text language like glyphsearch: the game's language global (BN 0x55992f0 + 0x400000, 19 = Korean, read with api->read, 1.09 eboot only; anything else = English). Korean: row labels, help lines, shape names, lock choices, the dialog. NOT translated (host bitmap font has no Korean): the F10 plugin screen (static rows), show_message banners, the page titles. The lock / shape choice values are shown in the language but kept in English inside (ltarget_en / k_shape_ko map them back). Untested in game. */
/* gem_menu 0.10.29: the "Roll the dice?" confirm text now shows the level band the roll stays in (it said "levels within 3", which was old: since 0.10.22 a roll stays in the band of the gem's current level) and the cost as bullet lines: "* Blood Echoes -20,000 (49,434 -> 29,434)", the materials and insight the same way, "[NOT ENOUGH]" when short. Built when the gem page rows are built (they are rebuilt after every roll). Untested: whether the dialog text takes '\n' line breaks. */
/* gem_menu 0.10.28: ROLL COST. By the gem's current level: 1-7 1000 echoes + 3 Blood Stone Shards; 8-14 20000 + 5 Twin Blood Stone Shards; 15-19 20000 + 1 Blood Stone Chunk + 5 insight; 20 200000 + 1 Blood Rock + 10 insight. Checked before the roll (a refusal costs nothing, and so does a roll refused for its locks), paid after it. Materials: amount lowered in the inventory entry (tested 0.10.27); echoes / insight through player_stat_set from on_frame (UNTESTED). A material may go down to 0 (untested, MAT_MIN_LEFT). Cost rows added to the plugin screen. Only "Roll the dice" costs; locks and shape change are free. */
/* gem_menu 0.10.27: the shard test button wrote through api->write only, which the host refuses for heap pages (rc 1: the amount stayed 21 in the 0.10.26 log); it now uses put32 like the gem edits (direct write after the refusal). Untested. */
/* gem_menu 0.10.26: TEST button "Test: take 1 Blood Stone Shard" in the Blood Gems menu: lowers the amount (3rd u32 of the inventory entry, the 0.10.25 log showed 21 / 7 / 37 / 2 for shard / twin shards / chunk / rock) by 1, never below 1, logs "TAKE shard ... read back". To see whether the inventory screen and a save follow. Untested; if the screen does not follow, the cost cannot be paid this way. */
/* gem_menu 0.10.25: (1) the plugin screen (F10 list) now has short guide rows (level bands, wear out, the curse chances, the table-calculated odd shape / odd effect chances, template pick); each help line says whether a number is ours or the game's. (2) DIAGNOSTIC action "Write materials to log" in the Blood Gems menu: logs the inventory entries of the workshop materials (goods 3000-3030) to find where the amount is, for a later roll cost; it writes nothing. Untested in game. */
/* gem_menu 0.10.24: the number of rolls before a gem wears out is a SLIDER on the plugin screen (F10 list), key decay_after, 0-30, 0 = never, default 10. Level 5 is still fixed. Whether the saved value is read at start depends on the config key name "gem_menu.decay_after" (untested: the log line "decay_after N (config ..)" shows what was read). */
/* gem_menu 0.10.23: DECAY: after ROLL_DECAY_AFTER (10) rolls of the same gem its effects drop to level DECAY_LEVEL (5). The fixed level bands keep later rolls in the 5-7 band, so it does not climb back; a restart only resets the roll counter. Untested in game. */
/* gem_menu 0.10.22: LEVEL BANDS (user choice): the gem's current level T picks a fixed band, 1-4, 5-7, 8-9, 10-12, 13-14, 15-17, 18-20, and a roll only gives levels inside that band (the game window = doping row + template offset is cut to the band; a doping row that misses the band is skipped). So a gem never leaves its band and a low gem cannot become 20; no counter or file is needed. Untested in game. */
/* gem_menu 0.10.21: logs why an effect row has or has no (min~max): "gem_chalice: RANGE effect <id> ... N templates fit, bands mask 0x.. -> ..." (one line per effect row each time the page is drawn). Nothing else changed. */
/* gem_menu 0.10.20: (1) TEMPLATE PICK WEIGHTS: half the game's drop-table chances (ItemLotParam, summed over all lots for the plain row; boss rows are common), half uniform. (2) Templates may have NO other (secondary) effect: the game's own rows decide (lot-weighted 89% have one; 35% at template tier 0, 80% tier 1, 93% tier 2, 100% tier 3). (3) The curse is kept with a chance by the level window's top: up to 9 -> 10%, 10-12 -> 30%, 13-14 -> 60%, 15+ -> 90% (a design choice, NOT in the game's tables; a locked curse is always kept). Both curse rows (the game's "curse" +1,000,000 and "strong curse" +2,000,000, identical in the tables) are used alike. Untested in game. */
/* gem_menu 0.10.19: (1) ONE LEVEL WINDOW per gem like the game: a roll picks a GemDropDoping row (6100-6539 family: tiers 5-7, 7-9, 10-12, 12-14, 15-17, i.e. shallow AND deep chalices) and a template; every effect takes a level in [row min + template offset (GemGen +0x28), row max + offset] (cap 20). Source: the game's own param tables + gem_row 0.6 logs (108 effects fit). (2) SHAPE from the template's shape weights x the doping row's multipliers (a radial-leaning row gives ~97% radial, the rest ~3% = OOS), no longer uniform over 5 shapes. (3) OOE: the category inside a pool is weighed by GemCategory manifestRate x100 for the groups of one randomly picked chalice type (about 2-3% of effects come from outside it, computed from GemDropModify / GemCategory). Not changed: template pick is uniform, a roll always has main + other + curse. Untested in game. */
/* gem_menu 0.10.17: the page order is now ... Roll the dice, Lock, 잠금 적용, Change shape to, 모양 바꾸기 (the lock rows are used more than the shape rows). */
/* gem_menu 0.10.16: the four lock switches (Lock Level / Shape / Effect / Curse, left-right only) are replaced by ONE choice row "Lock" (left / right picks Level, Shape, Effect 1, Effect 2 or Curse) and ONE button "잠금 적용" that locks / unlocks the picked one, like "Change shape to" + "모양 바꾸기". The button has no yes/no dialog. A locked one still shows "[잠금]" in its label. */
/* gem_menu 0.10.15: the label of an effect row shows its rating band again, "Effect 1 (5)", "Effect 2 (1)", "Curse (2)" (the band = the last digit of the effect kind; it follows the effect after a roll). Nothing else changed. */
/* gem_menu 0.10.14: the "(min~max)" in an effect's help line now shows only the bands the game's own templates allow for that effect together with the gem's other two effects (a gem with a band-5 main effect only has a band-1 other effect, so Effect 2 then shows no range); a gem that fits no template keeps the wide range of 0.10.13. */
/* gem_menu 0.10.12: THE DICE ONLY MAKE GEMS THE GAME CAN MAKE. A roll now picks one of the game's own gem templates (GemGenParam rows, ID >= 100000, that have exactly one main, one other and one curse slot: 182 in the 1.09 tables) and fills each slot from the categories that slot allows (a fixed category, a category group, or a directional id), so the main / other / curse of a roll always come together in some real template (the bands too: no more "blood % main + blood flat band 4"). Locked effects must fit a template together: if none does, the roll is refused with a message and nothing is written. Within a slot every allowed category is equally likely (the manifestRate weights are NOT used yet). Level handling and the lock rules are as before; the old loose roll is only the fallback when the templates could not be read. */
/* gem_menu 0.10.11: rating bands now come from the game's own gem templates (GemGenParam rows of ID >= 100000, 1.09 CSV: every slot resolved to its category / directional id / effect, 868 slots counted): main bands 2..6 (2:34 3:51 4:239 5:170 6:30), other 1..5 (1:184 2:22 3:4 4:54 5:22), curse 1..2 only (1:58 2:290). pick_band uses those shares; the help line's (min~max) uses the same band spans. Before: bands guessed from 33 gems of one save (curse band 5 10%, which no template produces). */
/* gem_menu 0.10.10: the help line (bottom text) of an effect row = the effect text as before + " (min~max)": the weakest and strongest value this kind of effect can have at the gem's CURRENT level (main bands 4-6, other 1 and 4, curse 2 and 5: the bands a roll uses, plus the effect's own band), read from the game's own tables. The rows' value column is unchanged. */
/* gem_menu 0.10.9: back to the 0.10.4 page: Level / Shape / Effect rows are INFO rows (value padded, help line = effect text, "[잠금]" in front of the label when locked), the lock rows (Lock Level / Shape / Effect / Curse, left-right) are at the bottom. */
/* gem_menu 0.10.8: the CHOICE strings of the effect rows are padded like the values were (0.10.7 left them unpadded, so the game drew the text large and cut it). */
/* gem_menu 0.10.7: back to rows with the value in the right column ("Effect 1  < text >"): Level, Shape and Effect 1-3 are CHOICE rows; LEFT / RIGHT toggles the lock ("[잠금]" in front of the label). The pad confirm button does not work on such rows. */
/* gem_menu 0.10.6: button rows show no value column (blank in the 0.10.5 test), so the current value is in the LABEL: "Level: Lv 17", "Shape: Radial", "[잠금] Effect 1: <text>". */
/* gem_menu 0.10.5: the lock rows are gone. LEVEL, SHAPE and EFFECT 1-3 are button rows: pressing one locks / unlocks it ("[잠금]" in front of its label), the help
 * line of an effect row is the effect's text again, the page ends at "모양 바꾸기". New: LEVEL LOCK (every effect keeps its level; a rolled effect takes the old level of its
 * slot). Because a label / help line changes with every press, the rows are built again each time, which puts the game's cursor on the top row (the 0.10.4 value-only
 * update cannot change a label or a help line). Whether a button row shows its value text (the effect) is a try.
 *
/* gem_menu 0.10.4: (1) FOCUS: a roll, a lock or a shape change no longer builds the page's rows again (that put the cursor back on the top row): the rows are
 * built once and only their values are set (panel_value). So labels and help lines are fixed text; a lock shows as "[잠금]" in the value of its effect (or the Shape
 * row), the "(n)" is gone from the labels, and the shape button's help is a fixed sentence (the picked shape is in the row above it). The rows are built again only
 * when a roll changes which effect rows the gem has. (2) VALUES: the effect's band (the kind's last digit, a tier of the value, not the level) is drawn by role
 * like real gems: main 6/5/4 (P0/P1/P2), other 1 or 4, curse 2 or 5; it was taken from the level, which gave values no gem has. A locked effect keeps its kind.
 *
/* gem_menu 0.10.3: (1) The gem list is in the inventory's standard order (radial, triangle, chipped, circle, droplet last; the list's own order inside a
 * shape), without the running "#n"; the number of carried gems is in the first row's label, "Refresh list (7)". (2) The locks are BUTTONS ("Lock Curse: ON"):
 * the pad's confirm and the press sound work on buttons, they did not on the switch rows. (3) LEVEL_FLOOR 14: a roll (+-3) no longer takes a level under 14
 * (a gem that is lower already can stay or rise); the plain +-3 walk drifted every gem toward the middle of 1-20. CURSE_CHANCE stays 100 on purpose
 * (main + other + curse every roll), set to 50 for the old half-and-half.
 *
/* gem_menu 0.10.2: (1) A locked effect is marked "[잠금]" in its row label (and the Shape row when the shape is locked); the page is redrawn when a lock
 * is switched. (2) FIX, two effects of one family on a gem: a locked curse (or other) was not yet counted when the other effects were rolled, so a rolled
 * "other" could repeat its family (stamina down + stamina up curse). The locked effects are now placed first. (3) A locked MAIN effect no longer freezes
 * the gem's level: like every lock it keeps the effect and its level follows the roll (old level +-3), the others are placed around it.
 *
/* gem_menu 0.10.1: (1) A LOCKED effect now follows the gem's level: it stays the same effect (family) but takes the gem's new level (the rolled main
 * effect's level, +-3 like the others) and the rating band of that level, so its % changes with the level. A locked main effect keeps its level and the
 * others are placed around it. (2) The gem list's help line is a fixed text ("인벤토리에 있는 혈석입니다."): the game's line help shows one short
 * sentence, so the three effects do not fit there (they stay in the log).
 *
/* gem_menu 0.10.0: THE DICE USE THE GAME'S OWN POOL. A roll now always gives a main effect, an other (secondary) effect and a curse (CURSE_CHANCE 100),
 * in that order; every effect comes from the game's GemCategoryParam / GemeffectParam tables read at run time (66 families: main / other / curse,
 * six rating bands each), so any effect the game can put on a gem can come up, not only those of the gems you carry. Two effects of one family
 * (the table's excludeGroupId, plus the text-family check of 0.9.0) never meet on a gem. The level is the old effect's level +-3 (1-20) and the effect's
 * kind is the one of that level's rating band (the number at the end of the gem's name). Locks work as before. NOT done: the game's rarity weights,
 * slot types per dungeon and the "which combinations drop" rules (every family is equally likely). Whether the gem's colour and name follow its
 * effects (fire, curse ...) is for the game to do; test it.
 *
/* gem_menu 0.9.0: (1) the "Change shape to" row no longer follows a roll: it only moves when you press left / right on it (it starts on the gem's
 * own shape when you open a gem); its button is now labelled "모양 바꾸기" (the long label was cut) and the game's yes/no dialog shows the picked
 * shape in the row's help line. (2) LOCKS: rows "Lock Effect 1/2", "Lock Curse" and "Lock shape" at the bottom of a gem's page; a roll leaves a locked
 * thing as it is and rolls the rest (a lock is by kind of effect - main / other / curse - and is cleared when you open another gem).
 * (3) DUPLICATES: two effects of one family no longer meet on a gem. The family is the game's own text without its value and without a trailing
 * 상승/하락, plus whether the value is a percent: so "스태미나 소모량 하락 (+8.8%)" (main) and "스태미나 소모량 하락 (+1.3%)" (other) and the stamina curse
 * are one family, while "물리 공격력 상승 (+15)" (flat) and "물리 공격력 상승 (+20.3%)" (percent) are two. This matches the excludeGroupId column of the
 * Hex Research "GemCategory" sheet (3100 stamina, 800 physical flat, 1700 physical percent, 1800 all attack, ...: main, other and curse of a family share it).
 * It is a rule made from names, not a read of the game's own table; it can be stricter than the game, never looser.
 *
 * gem_menu 0.8.0: SHAPE: the page's "Shape" row is only the gem's current shape. Below "Roll the dice" there are two rows: "Change shape to"
 * (left / right only picks a shape, nothing is written) and a button "<shape> 모양으로 바꾸시겠습니까" - the host asks "<label>?" in the game's
 * yes/no dialog and only on Yes is the shape written ("gem/apply"). TEXT FIT (a guess from the screenshots, see VALUE_SHRINK_AT): the game's value
 * column shows a text of 15-21 characters at full size and cuts it (the value after "(" was lost), while a 22-character text is drawn smaller and shows
 * whole; so a value of 15-21 characters is padded with spaces to 22, which should make the game draw it small and complete.
 *
 * gem_menu 0.7.0: "Refresh list" is the first row of the list. A gem's page is Level, Shape, the effects, then "Roll the dice" (its old place).
 * Shape is ONE row you change with left/right (a CHOICE: Radial|Triangle|Chipped|Circle|Droplet) instead of five buttons; the change comes to
 * on_option as "gem/shape". An effect row's label carries the rating band, "Effect 1 (5)" / "Curse (6)" (the number at the end of the gem's name:
 * 1-4 (1), 5-7 (2), 8-10 (3), 11-13 (4), 14-16 (5), 17-19 (6); none at 20), so its value column holds only the game's own text; the same text
 * is repeated in the help line under the row. ROLL FIX: the old roll kept the number of main/other slots, so a gem that had only a main effect
 * could never get a secondary (1-effect gems were common, 3-effect gems impossible). Now a roll always gives a main and a secondary effect
 * (an assumption: the Hex Research "Pri+Sec Combinations" sheet lists primary+secondary pairs for non-fixed gems), then the curse by CURSE_CHANCE,
 * and the effects are ordered main, other, curse. The tier rules (P0/P1/P2/S/C) are still NOT applied.
 *
 * gem_menu 0.4: the list and the gem page show the level (the game's Rating, the first effect's level); a roll now also
 * adds or drops the curse (CURSE_CHANCE percent it carries one) instead of keeping whatever the gem had; the pool of kinds only grows.
 *
 * gem_menu 0.3: the gem page also shows each effect's name (the game's own lookup; logged as "gem_chalice: name") and has "Roll the dice":
 * random shape, each effect re-picked among the kinds real gems have (main / other / curse kept apart), level +-3.
 *
 * gem_menu 0.2: pick a carried gem in the list, then press a shape button (Radial/Triangle/Chipped/Circle/Droplet) on its page.
 * The change is written straight into the gem object (roll_probe 0.6.4's proven direct write); press "Refresh list" to see it in the list.
 * Nothing is saved by this plugin itself, but the game may save the changed gem: test with a throwaway character.
 *
 * gem_menu 0.1: read-only step 1. A plugin menu page listing the Blood Gems the player CARRIES (inventory only).
 * Open it from the plugin's "Open Blood Gems" button in the overlay, press "Refresh list" to rebuild it.
 * Each row: "<shape> <slot>": effect ids. The same line goes to the log ("gem_menu:") so storage mixing can be checked:
 * put a gem in the chest, refresh, and see if its row disappears. Changes nothing in the game.
 * Route to the inventory is gem_probe's (WorldChrMan -> player -> vtable slot 0x1c8 -> inventory). */
#include "bbhost_plugin.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

static const BbHostApi* api;
static uint64_t g_gem_vtable;
#define MAX_ROWS 400

static int rd(uint64_t a, void* o, size_t n) { return api->read(a, o, n); }
static uint64_t rd64(uint64_t a) { uint64_t v = 0; if (rd(a, &v, 8) != 0) return 0; return v; }
static uint32_t rd32(uint64_t a) { uint32_t v = 0; rd(a, &v, 4); return v; }
static uint64_t to_bn(uint64_t rt) { const uint64_t b = api->guest_addr(0x400000u); return b ? rt - b + 0x400000u : 0; }

static const char* shape_name(int32_t m) {
    switch (m) {
    case 1: return "Radial";
    case 2: return "Triangle";
    case 4: return "Chipped";
    case 8: return "Circle";
    case 63: return "Droplet";
    default: return "?";
    }
}

static uint64_t inventory(void) {
    const uint64_t G = rd64(0x593e878ull);
    if (!G) return 0;
    const uint64_t P = rd64(G + 0x60);
    if (!P) return 0;
    const uint64_t vt = rd64(P);
    const uint64_t vt_bn = vt ? to_bn(vt) : 0;
    const uint64_t fn = vt_bn ? rd64(vt_bn + 0x1c8) : 0;
    if (!fn) return 0;
    BbCallRegs regs;
    memset(&regs, 0, sizeof regs);
    regs.arg[0] = P;
    if (api->call_guest(to_bn(fn), &regs) != 0) return 0;
    return regs.ret;
}

static void build_pool(void);
static char g_lbl[MAX_ROWS][48], g_val[MAX_ROWS][96], g_key[MAX_ROWS][16];
static uint32_t g_hnd[MAX_ROWS];
static uint32_t g_sel;
static BbOption g_rows[MAX_ROWS + 2];
static const char* const k_shape_nm[5] = {"Radial", "Triangle", "Chipped", "Circle", "Droplet"};
static const int32_t k_shape_mk[5] = {1, 2, 4, 8, 63};
/* 0.10.30: the game's text language (like glyphsearch): 0 English, 1 Korean */
static int g_ko;
#define T(en, ko) (g_ko ? (ko) : (en))
#define GAME_LANG_A_BN (0x55992f0ull + 0x400000ull)
#define KO_VALUE_A 19
static void apply_language(void) {
    int32_t a = -999;
    g_ko = 0;
    if (api->eboot_is_109 && api->eboot_is_109() && api->read && api->read(GAME_LANG_A_BN, &a, sizeof(a)) == 0 && a == KO_VALUE_A) g_ko = 1;
}
/* 0.11.8: a popup in the game's language (the same g_ko as the rows; checked again here so a popup before the first page still follows the language) */
static void msg_t(const char* en, const char* ko, float sec) { (void)ko; api->show_message(en, sec); } /* 0.11.11: the host banner font has no Korean (only the ASCII parentheses were drawn), so a popup is always English */
static const char* const k_shape_ko[5] = {"방사형", "삼각형", "결손형", "원형", "물방울형"};
static const char* shape_disp(const char* en) { /* the shape's name in the game's language */
    for (int i = 0; i < 5; ++i) if (strcmp(en, k_shape_nm[i]) == 0) return g_ko ? k_shape_ko[i] : en;
    return en;
}
/* the lock target: kept in English inside (g_lsel), shown in the language */
static void ltarget_disp(const char* en, char* out, size_t n) {
    if (strcmp(en, "Level") == 0) snprintf(out, n, "%s", T("Level", "레벨"));
    else if (strcmp(en, "Shape") == 0) snprintf(out, n, "%s", T("Shape", "모양"));
    else if (strcmp(en, "Curse") == 0) snprintf(out, n, "%s", T("Curse", "저주"));
    else if (strncmp(en, "Effect ", 7) == 0) snprintf(out, n, "%s%s", T("Effect ", "효과 "), en + 7);
    else snprintf(out, n, "%s", en);
}
static void ltarget_en(const char* v, char* out, size_t n) {
    if (strcmp(v, "레벨") == 0) snprintf(out, n, "Level");
    else if (strcmp(v, "모양") == 0) snprintf(out, n, "Shape");
    else if (strcmp(v, "저주") == 0) snprintf(out, n, "Curse");
    else if (strncmp(v, "효과 ", sizeof("효과 ") - 1) == 0) snprintf(out, n, "Effect %s", v + sizeof("효과 ") - 1);
    else snprintf(out, n, "%s", v);
}
static int g_lock[3];   /* roll keeps the main (0) / other (1) / curse (2) effect of the open gem as it is */
static int g_lock_shape; /* roll keeps the shape */
#define VALUE_FIT_MAX 14   /* up to this many characters the game's value column shows a text whole at full size */
#define VALUE_SHRINK_AT 22 /* from this many it draws the text smaller and whole (22 seen; 17-19 were cut at full size) */

typedef struct { uint32_t hnd; int32_t mask, ef[6]; int rank, w, i; uint32_t e[4]; uint64_t oa; } GemRow;
static GemRow g_tmp[MAX_ROWS];
static char g_rlbl[32];
static int shape_rank(int32_t m) { /* the inventory's standard order: radial, triangle, chipped, circle, droplet last */
    switch (m) {
    case 1: return 0;
    case 2: return 1;
    case 4: return 2;
    case 8: return 3;
    case 63: return 4;
    default: return 5;
    }
}

#define FAM_N 4
static const char* const k_fam_ko[FAM_N] = {"투메르", "그릇된 무덤", "로랑", "이즈"};
static const char* const k_fam_en[FAM_N] = {"Pthumeru", "Hintertomb", "Loran", "Isz"};
static int g_fam_sel = -1;    /* 0..3 = the chosen family, -1 = no choice (the old rule) */
/* 0.3.5: one gem list page and one gem page per chalice, because the host takes a page's title from the option table once */
static const char* const k_list_page[FAM_N] = {"list0", "list1", "list2", "list3"};
static const char* const k_gem_page[FAM_N] = {"gem0", "gem1", "gem2", "gem3"};
static const char* page_norm(const char* in, char* out, size_t cap) { /* "list2/x" -> "list/x", "gem2/x" -> "gem/x" */
    snprintf(out, cap, "%s", in);
    for (char* q = out; (q = strchr(q, '/')) != 0; ++q)
        if (q > out && q[-1] >= '0' && q[-1] <= '3' && ((q - out >= 4 && !strncmp(q - 4, "gem", 3)) || (q - out >= 5 && !strncmp(q - 5, "list", 4)))) { memmove(q - 1, q, strlen(q) + 1); --q; }
    return out;
}
static void refresh(void) {
    const int fam = g_fam_sel < 0 ? 0 : g_fam_sel;
    size_t n = 0, ng = 0;
    apply_language();
    const uint64_t inv = inventory();
    const uint64_t tbl = rd64(0x593e990ull);
    if (!inv || !tbl) {
        api->log("gem_chalice: no inventory yet (load a save)");
        msg_t("Blood Gems: load a character first", "혈석: 먼저 캐릭터를 불러오세요", 3.0f);
        return;
    }
    build_pool(); /* the game's pool of effects, read once the tables are loaded */
    const uint32_t cnt = rd32(inv + 0x34c), last = rd32(inv + 0x3b0);
    const uint64_t lists[2] = {rd64(inv + 0x380), rd64(inv + 0x370)};
    for (int w = 0; w < 2; ++w) { /* both lists, as gem_probe did: the gems may be in the second */
        const uint64_t list = lists[w];
        const int32_t cn = w ? (int32_t)(last + 1 - cnt) : (int32_t)cnt;
        api->log("gem_chalice: list%d at 0x%llx count %d", w + 1, (unsigned long long)list, (int)cn);
        if (!list || cn <= 0 || cn > 0x2000) continue;
        for (int32_t i = 0; i < cn && ng < MAX_ROWS - 3; ++i) {
            uint32_t e[4];
            if (rd(list + 16u * (uint32_t)i, e, 16) != 0) break;
            if (e[0] == 0 || (e[1] >> 28) != 8) continue; /* gems only */
            const uint64_t oa = rd64(tbl + 8 + 8ull * (e[0] & 0xffff));
            if (!oa) continue;
            GemRow* g = &g_tmp[ng];
            g->mask = 0;
            rd(oa + 0x1c, &g->mask, 4);
            for (int k = 0; k < 6; ++k) { g->ef[k] = -1; rd(oa + 0x20 + 4u * (unsigned)k, &g->ef[k], 4); }
            { /* Caryll runes are gem objects too: their effect ids are 7 digits (1100001, 2108001); blood gem effects are 6 digits */
                int rune = 1; /* a rune has only 7-digit effects; a gem with any 6-digit effect stays (one has 140620 + 1103002) */
                for (int k = 0; k < 6; ++k) if (g->ef[k] != -1 && g->ef[k] < 1000000) rune = 0;
                if (rune) continue;
            }
            g->hnd = e[0];
            memcpy(g->e, e, sizeof e);
            g->oa = oa;
            g->w = w;
            g->i = (int)i;
            g->rank = shape_rank(g->mask);
            ++ng;
        }
    }
    for (size_t i = 1; i < ng; ++i) { /* stable: by shape in the inventory's order, the list's own order within a shape */
        GemRow t = g_tmp[i];
        size_t j = i;
        while (j > 0 && g_tmp[j - 1].rank > t.rank) { g_tmp[j] = g_tmp[j - 1]; --j; }
        g_tmp[j] = t;
    }
    snprintf(g_rlbl, sizeof g_rlbl, T("Refresh list (%u)", "목록 새로고침 (%u)"), (unsigned)ng); /* the number of carried gems next to the button */
    g_rows[n++] = (BbOption){BB_OPT_ACTION | BB_OPT_LIVE, "refresh", g_rlbl, T("Reads the carried Blood Gems again.", "가지고 있는 혈석을 다시 읽습니다."), 0, 0, 0, 0}; /* always the top row */
    for (size_t q = 0; q < ng; ++q) {
        const GemRow* g = &g_tmp[q];
        snprintf(g_key[n], sizeof g_key[n], "g%u", (unsigned)n);
        int lv = -1; /* Rating: the level of the first effect (id % 100) */
        for (int k = 0; k < 6 && lv < 0; ++k) if (g->ef[k] != -1) lv = g->ef[k] % 100;
        snprintf(g_lbl[n], sizeof g_lbl[n], "%s Lv%d", shape_disp(shape_name(g->mask)), lv); /* no running number: the list is in the inventory's order */
        char* p = g_val[n];
        p[0] = 0;
        for (int k = 0; k < 6; ++k)
            if (g->ef[k] != -1) {
                size_t l = strlen(p);
                snprintf(p + l, sizeof g_val[n] - l, "%s%d", l ? ", " : "", (int)g->ef[k]);
            }
        if (!p[0]) strcpy(p, "-");
        api->log("gem_chalice: list%d[%d] handle 0x%08x item 0x%08x qty %d x 0x%08x obj 0x%llx mask %d effects %s", g->w + 1, g->i, g->e[0], g->e[1], (int)g->e[2], g->e[3],
                 (unsigned long long)g->oa, (int)g->mask, p);
        g_hnd[n] = g->hnd;
        g_rows[n] = (BbOption){BB_OPT_ACTION | BB_OPT_OPEN | BB_OPT_LIVE, g_key[n], g_lbl[n], T("A Blood Gem in your inventory.", "인벤토리에 있는 혈석입니다."), k_gem_page[fam], 0, 0, 0}; /* the game shows one line of help, so no effects here; the ids are in the log */
        ++n;
    }
    api->log("gem_chalice: %d gems listed (inventory count %u)", (int)ng, (unsigned)cnt);
    api->panel_rows("gem_chalice", k_list_page[fam], g_rows, n);
}

/* ---- the selected gem ---- */
static uint64_t sel_obj(void) { /* its object, checked: still a gem and still that handle. 0 when not */
    const uint64_t tbl = rd64(0x593e990ull);
    if (!g_sel || !tbl) return 0;
    const uint64_t oa = rd64(tbl + 8 + 8ull * (g_sel & 0xffff));
    if (!oa) return 0;
    if (g_gem_vtable && rd64(oa) != g_gem_vtable) return 0;
    if (rd32(oa + 8) != g_sel) return 0;
    return oa;
}

static int put32(uint64_t a, int32_t v) { /* the host refuses heap pages (rc 1): the guest heap is in this process, write straight in */
    const int rc = api->write(a, &v, 4);
    if (rc != 0) *(volatile int32_t*)(uintptr_t)a = v;
    return rc;
}

/* The game's own effect-name lookup, the one the pickup-info patch calls (BN 0x136f340: message manager, 0, category 0x23, effect id). */
static void effect_name(int32_t id, char* out, size_t cap) {
    out[0] = 0;
    const uint64_t mgr = rd64(0x5940300ull);
    if (!mgr || id < 0 || cap < 8) return;
    BbCallRegs r;
    memset(&r, 0, sizeof r);
    r.arg[0] = mgr;
    r.arg[2] = 0x23;
    r.arg[3] = (uint32_t)id;
    if (api->call_guest(0x136f340ull, &r) != 0 || !r.ret) return;
    size_t o = 0;
    for (int i = 0; i < 48; ++i) { /* UTF-16 to UTF-8; '<' and '&' dropped as the patch's own copy does */
        uint16_t c = 0;
        if (rd(r.ret + 2u * (unsigned)i, &c, 2) != 0 || c == 0) break;
        if (c == '<' || c == '&') continue;
        if (c < 0x80) { if (o + 1 < cap) out[o++] = (char)c; }
        else if (c < 0x800) { if (o + 2 < cap) { out[o++] = (char)(0xC0 | (c >> 6)); out[o++] = (char)(0x80 | (c & 0x3F)); } }
        else if (o + 3 < cap) { out[o++] = (char)(0xE0 | (c >> 12)); out[o++] = (char)(0x80 | ((c >> 6) & 0x3F)); out[o++] = (char)(0x80 | (c & 0x3F)); }
    }
    out[o] = 0;
}

/* Effect class by kind (id / 100): 0 main (4-digit kind), 2 curse, 1 other secondary. The curse kinds are the ones the pickup-info patch
 * paints red: bit (kind % 1000) / 10 of its table 00 00 00 10 14 92 00 00 80 02 00 00. */
static int effect_class(int32_t e) {
    static const uint8_t red[12] = {0, 0, 0, 0x10, 0x14, 0x92, 0, 0, 0x80, 0x02, 0, 0};
    const int kind = e / 100;
    if (kind >= 1000) return 0;
    const int b = (kind % 1000) / 10;
    return (b < 96 && ((red[b >> 3] >> (b & 7)) & 1)) ? 2 : 1;
}

/* THE GEM PAGE. Level, Shape and Effect 1-3 are BUTTON rows: pressing one locks / unlocks that thing (the pad's confirm and the press sound work on buttons), a locked row
 * has "[잠금]" in front of its label, its value column is the current text (a try: a button row may not show a value) and its help line is the effect's own text.
 * The rows are built again after every change (a roll, a lock, a shape), which puts the game's cursor on the top row: the API has no way to keep it. */
static const char* roll_help(const int32_t* ef); /* defined after the cost code */
static void roll_rows(const int32_t* ef, BbOption* r, size_t* n);
static int roll_band(const int32_t* ef, int* lo, int* hi);
static int g_lock_level; /* roll keeps every effect's level as it is */
static char g_lsel[16] = "Level"; /* the lock target picked on the gem's page: Level, Shape, Effect n or Curse */

static int g_cost_on = 1; /* 0.11.12: the plugin screen's checkbox "cost_on" (default on): 0 = rolls are free */
static int g_oddsup = 0; /* 0.11.10: the plugin screen's checkbox "odds_up": 0.3.7: "odds_up" raises the outside-group effects (OOE_TARGET_PCT); "shape_up" raises the other shapes (OOS_TARGET_PCT); the cost does not change */
#define OOE_TARGET_PCT 30 /* 0.3.7: with "odds_up" on, a slot that has BOTH candidates inside the chalice's groups and outside gives an outside effect at least this % of the time */
#define OOS_TARGET_PCT 20 /* 0.3.7: with "shape_up" on, a shape other than the chalice's main shape comes up at least this % of the time (shape lock off) */
static int g_shapeup = 0; /* 0.3.7: the checkbox "shape_up" */
/* 0.3.9: after a roll the page marks what hit the "other" side: [OOS] on the Shape row (the shape is not the design's main shape), [OOE] on an effect row (the effect comes from outside the chalice's groups). The mark is kept only while the gem still looks as the roll left it. */
static int g_ooe_flag[4];   /* natural_roll_one: slot c (0 main, 1 other) rolled an effect from outside the chalice's groups */
static int g_roll_oos;      /* the last roll drew a shape other than the main one */
static uint32_t g_mk_h; static int32_t g_mk_mask, g_mk_e[6]; static int g_mk_oos, g_mk_ooe[6]; /* the marks of the last roll: the gem (handle, shape, effects) they belong to */
static void boost_out(double* w, const char* in, int n, double wi, double wo) { /* raise the outside candidates (in[k] == 0) so their total share is at least OOE_TARGET_PCT; a slot with only inside or only outside candidates is left as it is */
    const double t = OOE_TARGET_PCT / 100.0;
    if (!(wi > 0 && wo > 0) || wo / (wi + wo) >= t) return;
    const double f = t * wi / ((1.0 - t) * wo);
    for (int k = 0; k < n; ++k) if (!in[k]) w[k] *= f;
}
static uint32_t rnd(void);
static int shape_draw(const double* w, int top, int* oos) { /* draws a shape slot by the weights w[0..5]; *oos = 1 when it is not the heaviest one (top). -1: nothing to draw */
    double sum = 0;
    int pq = -1;
    for (int q = 0; q < 6; ++q) if (w[q] > 0) sum += w[q];
    if (sum > 0) {
        double x = (double)(rnd() % 1000000u) / 1000000.0 * sum;
        for (int q = 0; q < 6; ++q) if (w[q] > 0) { pq = q; if (x < w[q]) break; x -= w[q]; }
    }
    *oos = pq >= 0 && pq != top;
    return pq;
}
static void boost_shape(double* w) { /* w[0..5] shape weights: the heaviest shape keeps its weight, the others are raised so their total share is at least OOS_TARGET_PCT */
    int top = 0;
    for (int q = 1; q < 6; ++q) if (w[q] > w[top]) top = q;
    double others = 0;
    for (int q = 0; q < 6; ++q) if (q != top && w[q] > 0) others += w[q];
    const double t = OOS_TARGET_PCT / 100.0;
    if (!(w[top] > 0 && others > 0) || others / (w[top] + others) >= t) return;
    const double f = t * w[top] / ((1.0 - t) * others);
    for (int q = 0; q < 6; ++q) if (q != top && w[q] > 0) w[q] *= f;
}
static int g_debug = 0; /* 0.11.7: the plugin screen's checkbox "Write a debug log": extra log lines (templates, effect names, materials); the roll results and costs are always logged */
static void gem_read(uint64_t* oa, int32_t* mask, int32_t* ef) {
    *oa = sel_obj();
    *mask = 0;
    for (int k = 0; k < 6; ++k) ef[k] = -1;
    if (*oa) {
        rd(*oa + 0x1c, mask, 4);
        for (int k = 0; k < 6; ++k) rd(*oa + 0x20 + 4u * (unsigned)k, &ef[k], 4);
    }
}

static void pad_value(char* out, size_t cap) { /* padded to 22 characters so the game draws a 15-21 character text small and whole */
    int cp = 0; /* characters, not bytes */
    for (const char* q = out; *q; ++q) if (((unsigned char)*q & 0xC0) != 0x80) ++cp;
    size_t l = strlen(out);
    for (; cp > VALUE_FIT_MAX && cp < VALUE_SHRINK_AT && l + 1 < cap; ++cp) out[l++] = ' ';
    out[l] = 0;
}

static void effect_range(int32_t id, char* out, size_t cap); /* defined with the pool code below */
static int effect_range_real(const int32_t* ef, int k, char* out, size_t cap); /* the range of the bands the game's templates allow for this gem */

/* ===== gem_chalice 0.1: THE CHALICE CHOICE. Per-chalice pools of chest gem designs (GemGenParam ids), read from the game files:
 * the m29 map files (MSB treasure events) -> ItemLotParam (kind 8 = a gem; the item id is the GemGenParam id) -> counted per map folder.
 * WHICH designs a chalice can give is exact; the weights (cnt) are ESTIMATES: the chest count of all 100 pieces of the map (a run uses only some pieces),
 * chests only (boss rooms and enemy drops are not counted). A root chalice (xx00 / xx02) uses its own map folder (a sinister one the _20/_21 folders);
 * a plain chalice (xx09) is ASSUMED to use the same map as its root chalice. 6532 is ASSUMED to use the sinister folders (the param row points to 53_00).
 * dop = the k_prof profile whose GemDropDoping row is identical (checked in the files: 6109=6100, 6302=6300, 6532=6530 ...).
 * The 4 families have no design in common. The short ritual chalice (4105) has no map and is not listed. */
typedef struct { int id; int cnt; } GPoolEnt;
typedef struct { int chalice, family, dop, n; const GPoolEnt* e; const char* ko; const char* en; } GPool;
/* gem_pools_v2: each pool = every design the chalice can produce (chests + enemies + boss rooms + events), cnt 1 = can appear (not a probability) */
static const GPoolEnt gp_6100[] = {{50500,1}, {50800,1}, {51100,1}, {51105,1}, {51110,1}, {52300,1}, {52305,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53020,1}, {53021,1}, {53120,1}, {53705,1}, {53720,1}, {53800,1}, {60000,1}, {60400,1}, {80110,1}, {80120,1}, {81110,1}, {81120,1}, {190010,1}};  /* 29 designs */
static const GPoolEnt gp_6109[] = {{50500,1}, {50800,1}, {51100,1}, {51105,1}, {51110,1}, {52300,1}, {52305,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53020,1}, {53021,1}, {53120,1}, {53705,1}, {53720,1}, {53800,1}, {60000,1}, {60400,1}, {80110,1}, {80120,1}, {81110,1}, {81120,1}, {190010,1}};  /* same as 6100 (assumed) */
static const GPoolEnt gp_6200[] = {{50000,1}, {50500,1}, {50600,1}, {50605,1}, {50800,1}, {51100,1}, {51105,1}, {51110,1}, {51710,1}, {51720,1}, {52200,1}, {52300,1}, {52305,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52720,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53020,1}, {53021,1}, {53120,1}, {53705,1}, {53710,1}, {53720,1}, {53800,1}, {60000,1}, {60400,1}, {80110,1}, {80120,1}, {80140,1}, {80141,1}, {81110,1}, {81120,1}, {81140,1}, {190020,1}};  /* 41 designs */
static const GPoolEnt gp_6209[] = {{50000,1}, {50500,1}, {50600,1}, {50605,1}, {50800,1}, {51100,1}, {51105,1}, {51110,1}, {51710,1}, {51720,1}, {52200,1}, {52300,1}, {52305,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52720,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53020,1}, {53021,1}, {53120,1}, {53705,1}, {53710,1}, {53720,1}, {53800,1}, {60000,1}, {60400,1}, {80110,1}, {80120,1}, {80140,1}, {80141,1}, {81110,1}, {81120,1}, {81140,1}, {190020,1}};  /* same as 6200 (assumed) */
static const GPoolEnt gp_6210[] = {{50000,1}, {50320,1}, {50500,1}, {50800,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51520,1}, {51710,1}, {52300,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53020,1}, {53021,1}, {53120,1}, {53705,1}, {53710,1}, {53720,1}, {53800,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80210,1}, {80220,1}, {80240,1}, {80241,1}, {81210,1}, {81220,1}, {81240,1}, {190120,1}};  /* 40 designs */
static const GPoolEnt gp_6219[] = {{50000,1}, {50320,1}, {50500,1}, {50800,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51520,1}, {51710,1}, {52300,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53020,1}, {53021,1}, {53120,1}, {53705,1}, {53710,1}, {53720,1}, {53800,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80210,1}, {80220,1}, {80240,1}, {80241,1}, {81210,1}, {81220,1}, {81240,1}, {190120,1}};  /* same as 6210 (assumed) */
static const GPoolEnt gp_6300[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50300,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {50800,1}, {51100,1}, {51105,1}, {51110,1}, {51700,1}, {51710,1}, {51720,1}, {52200,1}, {52205,1}, {52300,1}, {52305,1}, {52400,1}, {52405,1}, {52406,1}, {52500,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52720,1}, {52721,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53420,1}, {53520,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {60000,1}, {60400,1}, {80110,1}, {80120,1}, {80140,1}, {80141,1}, {81110,1}, {81120,1}, {81140,1}, {103102,1}, {190030,1}};  /* 58 designs */
static const GPoolEnt gp_6309[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50300,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {50800,1}, {51100,1}, {51105,1}, {51110,1}, {51700,1}, {51710,1}, {51720,1}, {52200,1}, {52205,1}, {52300,1}, {52305,1}, {52400,1}, {52405,1}, {52406,1}, {52500,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52720,1}, {52721,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53420,1}, {53520,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {60000,1}, {60400,1}, {80110,1}, {80120,1}, {80140,1}, {80141,1}, {81110,1}, {81120,1}, {81140,1}, {103102,1}, {190030,1}};  /* same as 6300 (assumed) */
static const GPoolEnt gp_6302[] = {{50000,1}, {50300,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {50800,1}, {51100,1}, {51105,1}, {51110,1}, {51700,1}, {51710,1}, {51720,1}, {52200,1}, {52300,1}, {52305,1}, {52400,1}, {52405,1}, {52406,1}, {52500,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52720,1}, {52721,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53420,1}, {53520,1}, {53705,1}, {53710,1}, {53800,1}, {60000,1}, {60400,1}, {80110,1}, {80120,1}, {81110,1}, {81120,1}, {103102,1}, {190030,1}};  /* 50 designs */
static const GPoolEnt gp_6310[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50310,1}, {50320,1}, {50500,1}, {50800,1}, {50900,1}, {50905,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51510,1}, {51520,1}, {51700,1}, {51710,1}, {52205,1}, {52300,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52721,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53420,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80210,1}, {80220,1}, {80240,1}, {80241,1}, {81210,1}, {81220,1}, {81240,1}, {101801,1}, {102101,1}, {102201,1}, {102301,1}, {190130,1}};  /* 54 designs */
static const GPoolEnt gp_6319[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50310,1}, {50320,1}, {50500,1}, {50800,1}, {50900,1}, {50905,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51510,1}, {51520,1}, {51700,1}, {51710,1}, {52205,1}, {52300,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52721,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53420,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80210,1}, {80220,1}, {80240,1}, {80241,1}, {81210,1}, {81220,1}, {81240,1}, {101801,1}, {102101,1}, {102201,1}, {102301,1}, {190130,1}};  /* same as 6310 (assumed) */
static const GPoolEnt gp_6312[] = {{50000,1}, {50310,1}, {50500,1}, {50800,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51510,1}, {51520,1}, {51700,1}, {51710,1}, {52300,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52721,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53420,1}, {53705,1}, {53710,1}, {53800,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80210,1}, {80220,1}, {81210,1}, {81220,1}, {101801,1}, {102101,1}, {102201,1}, {102301,1}, {190130,1}};  /* 43 designs */
static const GPoolEnt gp_6401[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50300,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {51100,1}, {51105,1}, {51110,1}, {51520,1}, {51700,1}, {51710,1}, {52200,1}, {52205,1}, {52300,1}, {52305,1}, {52400,1}, {52405,1}, {52406,1}, {52500,1}, {52505,1}, {52506,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52720,1}, {52721,1}, {52800,1}, {52801,1}, {52900,1}, {53000,1}, {53001,1}, {53005,1}, {53006,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53410,1}, {53420,1}, {53520,1}, {53620,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80110,1}, {80120,1}, {80140,1}, {81110,1}, {81120,1}, {81140,1}, {100602,1}, {101702,1}, {190040,1}};  /* 67 designs */
static const GPoolEnt gp_6409[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50300,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {51100,1}, {51105,1}, {51110,1}, {51520,1}, {51700,1}, {51710,1}, {52200,1}, {52205,1}, {52300,1}, {52305,1}, {52400,1}, {52405,1}, {52406,1}, {52500,1}, {52505,1}, {52506,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52720,1}, {52721,1}, {52800,1}, {52801,1}, {52900,1}, {53000,1}, {53001,1}, {53005,1}, {53006,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53410,1}, {53420,1}, {53520,1}, {53620,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80110,1}, {80120,1}, {80140,1}, {81110,1}, {81120,1}, {81140,1}, {100602,1}, {101702,1}, {190040,1}};  /* same as 6401 (assumed) */
static const GPoolEnt gp_6420[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50100,1}, {50105,1}, {50200,1}, {50400,1}, {50405,1}, {50500,1}, {50800,1}, {50900,1}, {50905,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51200,1}, {51510,1}, {51520,1}, {51700,1}, {51710,1}, {51800,1}, {51810,1}, {52205,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52721,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53210,1}, {53220,1}, {53410,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {60000,1}, {60400,1}, {80310,1}, {80311,1}, {80320,1}, {80321,1}, {80340,1}, {81310,1}, {81320,1}, {81321,1}, {81340,1}, {101402,1}, {101602,1}, {190240,1}};  /* 58 designs */
static const GPoolEnt gp_6429[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50100,1}, {50105,1}, {50200,1}, {50400,1}, {50405,1}, {50500,1}, {50800,1}, {50900,1}, {50905,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51200,1}, {51510,1}, {51520,1}, {51700,1}, {51710,1}, {51800,1}, {51810,1}, {52205,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52721,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53210,1}, {53220,1}, {53410,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {60000,1}, {60400,1}, {80310,1}, {80311,1}, {80320,1}, {80321,1}, {80340,1}, {81310,1}, {81320,1}, {81321,1}, {81340,1}, {101402,1}, {101602,1}, {190240,1}};  /* same as 6420 (assumed) */
static const GPoolEnt gp_6500[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50300,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {50700,1}, {51100,1}, {51105,1}, {51110,1}, {51700,1}, {51710,1}, {52200,1}, {52205,1}, {52300,1}, {52305,1}, {52400,1}, {52405,1}, {52406,1}, {52500,1}, {52505,1}, {52506,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52720,1}, {52721,1}, {52800,1}, {52801,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53410,1}, {53411,1}, {53420,1}, {53421,1}, {53520,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80110,1}, {80120,1}, {80140,1}, {81110,1}, {81120,1}, {81140,1}, {100303,1}, {100703,1}, {100803,1}, {101703,1}, {102905,1}, {103105,1}, {190050,1}, {190051,1}};  /* 71 designs */
static const GPoolEnt gp_6509[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50300,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {50700,1}, {51100,1}, {51105,1}, {51110,1}, {51700,1}, {51710,1}, {52200,1}, {52205,1}, {52300,1}, {52305,1}, {52400,1}, {52405,1}, {52406,1}, {52500,1}, {52505,1}, {52506,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52720,1}, {52721,1}, {52800,1}, {52801,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53410,1}, {53411,1}, {53420,1}, {53421,1}, {53520,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80110,1}, {80120,1}, {80140,1}, {81110,1}, {81120,1}, {81140,1}, {100303,1}, {100703,1}, {100803,1}, {101703,1}, {102905,1}, {103105,1}, {190050,1}, {190051,1}};  /* same as 6500 (assumed) */
static const GPoolEnt gp_6502[] = {{50000,1}, {50300,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {50700,1}, {50800,1}, {51100,1}, {51105,1}, {51110,1}, {51700,1}, {51710,1}, {52200,1}, {52300,1}, {52305,1}, {52400,1}, {52405,1}, {52406,1}, {52500,1}, {52505,1}, {52506,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52720,1}, {52721,1}, {52800,1}, {52801,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53210,1}, {53410,1}, {53411,1}, {53420,1}, {53421,1}, {53520,1}, {53705,1}, {53710,1}, {53800,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80110,1}, {80120,1}, {81110,1}, {81120,1}, {100303,1}, {100703,1}, {100803,1}, {101703,1}, {102905,1}, {103105,1}, {190050,1}, {190051,1}};  /* 66 designs */
static const GPoolEnt gp_6520[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50100,1}, {50105,1}, {50200,1}, {50400,1}, {50405,1}, {50500,1}, {50800,1}, {50900,1}, {50905,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51200,1}, {51510,1}, {51700,1}, {51710,1}, {51800,1}, {51810,1}, {52205,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52721,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53210,1}, {53220,1}, {53320,1}, {53410,1}, {53411,1}, {53620,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {60000,1}, {60400,1}, {80310,1}, {80320,1}, {80321,1}, {80340,1}, {81310,1}, {81320,1}, {81321,1}, {81340,1}, {100403,1}, {100503,1}, {101403,1}, {101603,1}, {102003,1}, {102103,1}, {102403,1}, {190250,1}, {190251,1}};  /* 65 designs */
static const GPoolEnt gp_6529[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50100,1}, {50105,1}, {50200,1}, {50400,1}, {50405,1}, {50500,1}, {50800,1}, {50900,1}, {50905,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51200,1}, {51510,1}, {51700,1}, {51710,1}, {51800,1}, {51810,1}, {52205,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52721,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53210,1}, {53220,1}, {53320,1}, {53410,1}, {53411,1}, {53620,1}, {53705,1}, {53710,1}, {53800,1}, {53905,1}, {60000,1}, {60400,1}, {80310,1}, {80320,1}, {80321,1}, {80340,1}, {81310,1}, {81320,1}, {81321,1}, {81340,1}, {100403,1}, {100503,1}, {101403,1}, {101603,1}, {102003,1}, {102103,1}, {102403,1}, {190250,1}, {190251,1}};  /* same as 6520 (assumed) */
static const GPoolEnt gp_6522[] = {{50000,1}, {50100,1}, {50105,1}, {50200,1}, {50400,1}, {50405,1}, {50500,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51200,1}, {51510,1}, {51700,1}, {51710,1}, {51800,1}, {51810,1}, {52305,1}, {52500,1}, {52505,1}, {52506,1}, {52721,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53110,1}, {53120,1}, {53210,1}, {53220,1}, {53320,1}, {53410,1}, {53411,1}, {53620,1}, {53705,1}, {53710,1}, {53800,1}, {60000,1}, {60400,1}, {80310,1}, {80320,1}, {80321,1}, {81310,1}, {81320,1}, {81321,1}, {100403,1}, {100503,1}, {101403,1}, {101603,1}, {102003,1}, {102103,1}, {102403,1}, {190250,1}, {190251,1}};  /* 55 designs */
static const GPoolEnt gp_6530[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50101,1}, {50300,1}, {50310,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {51000,1}, {51100,1}, {51105,1}, {51110,1}, {51600,1}, {51700,1}, {51710,1}, {51900,1}, {51901,1}, {51906,1}, {52020,1}, {52110,1}, {52120,1}, {52200,1}, {52205,1}, {52206,1}, {52305,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52721,1}, {52800,1}, {52801,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53520,1}, {53620,1}, {53705,1}, {53800,1}, {53905,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80410,1}, {80420,1}, {80440,1}, {81410,1}, {81420,1}, {81440,1}, {100203,1}, {101303,1}, {101803,1}, {102203,1}, {102303,1}, {190350,1}};  /* 65 designs */
static const GPoolEnt gp_6539[] = {{50000,1}, {50005,1}, {50006,1}, {50007,1}, {50101,1}, {50300,1}, {50310,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {51000,1}, {51100,1}, {51105,1}, {51110,1}, {51600,1}, {51700,1}, {51710,1}, {51900,1}, {51901,1}, {51906,1}, {52020,1}, {52110,1}, {52120,1}, {52200,1}, {52205,1}, {52206,1}, {52305,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52721,1}, {52800,1}, {52801,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53520,1}, {53620,1}, {53705,1}, {53800,1}, {53905,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80410,1}, {80420,1}, {80440,1}, {81410,1}, {81420,1}, {81440,1}, {100203,1}, {101303,1}, {101803,1}, {102203,1}, {102303,1}, {190350,1}};  /* same as 6530 (assumed) */
static const GPoolEnt gp_6532[] = {{50000,1}, {50101,1}, {50300,1}, {50310,1}, {50500,1}, {50600,1}, {50601,1}, {50605,1}, {50606,1}, {50800,1}, {51000,1}, {51005,1}, {51100,1}, {51105,1}, {51110,1}, {51600,1}, {51700,1}, {51710,1}, {51900,1}, {51901,1}, {51906,1}, {52020,1}, {52110,1}, {52120,1}, {52200,1}, {52206,1}, {52305,1}, {52600,1}, {52605,1}, {52607,1}, {52608,1}, {52620,1}, {52710,1}, {52711,1}, {52721,1}, {52800,1}, {52801,1}, {52900,1}, {53000,1}, {53001,1}, {53010,1}, {53011,1}, {53520,1}, {53620,1}, {53705,1}, {53800,1}, {54005,1}, {60000,1}, {60300,1}, {60400,1}, {80410,1}, {80420,1}, {81410,1}, {81420,1}, {100203,1}, {101303,1}, {101803,1}, {102203,1}, {102303,1}, {190350,1}};  /* 60 designs */
static const GPool k_gpool[] = {
    {6109, 1, 6100, 29, gp_6109, "투메르의 성배", "Pthumeru Chalice"},
    {6100, 1, 6100, 29, gp_6100, "투메르의 범성배", "Pthumeru Root Chalice"},
    {6209, 1, 6200, 41, gp_6209, "중앙 투메르의 성배", "Central Pthumeru Chalice"},
    {6200, 1, 6200, 41, gp_6200, "중앙 투메르의 범성배", "Central Pthumeru Root Chalice"},
    {6309, 1, 6300, 58, gp_6309, "깊은 투메르의 성배", "Lower Pthumeru Chalice"},
    {6300, 1, 6300, 58, gp_6300, "깊은 투메르의 범성배", "Lower Pthumeru Root Chalice"},
    {6302, 1, 6300, 50, gp_6302, "불길하고 깊은 투메르의 범성배", "Sinister Lower Pthumeru Root Chalice"},
    {6409, 1, 6401, 67, gp_6409, "모독의 성배", "Cursed and Defiled Chalice"},
    {6401, 1, 6401, 67, gp_6401, "저주받은 모독의 범성배", "Defiled Root Chalice"},
    {6509, 1, 6500, 71, gp_6509, "투메르 일의 대성배", "Great Pthumeru Ihyll Chalice"},
    {6500, 1, 6500, 71, gp_6500, "투메르 일의 범성배", "Pthumeru Ihyll Root Chalice"},
    {6502, 1, 6502, 66, gp_6502, "투메르 일의 불길한 범성배", "Sinister Pthumeru Ihyll Root Chalice"},
    {6219, 2, 6210, 40, gp_6219, "그릇된 무덤의 성배", "Hintertomb Chalice"},
    {6210, 2, 6210, 40, gp_6210, "그릇된 무덤의 범성배", "Hintertomb Root Chalice"},
    {6319, 2, 6310, 54, gp_6319, "깊은 무덤의 성배", "Lower Hintertomb Chalice"},
    {6310, 2, 6310, 54, gp_6310, "깊은 무덤의 범성배", "Lower Hintertomb Root Chalice"},
    {6312, 2, 6310, 43, gp_6312, "불길하고 깊은 무덤의 범성배", "Sinister Hintertomb Root Chalice"},
    {6429, 3, 6420, 58, gp_6429, "병든 로랑의 성배", "Ailing Loran Chalice"},
    {6420, 3, 6420, 58, gp_6420, "병든 로랑의 범성배", "Ailing Loran Root Chalice"},
    {6529, 3, 6520, 65, gp_6529, "깊은 로랑의 성배", "Lower Loran Chalice"},
    {6520, 3, 6520, 65, gp_6520, "깊은 로랑의 범성배", "Lower Ailing Loran Root Chalice"},
    {6522, 3, 6522, 55, gp_6522, "불길하고 깊은 로랑의 범성배", "Sinister Lower Loran Root Chalice"},
    {6539, 4, 6530, 65, gp_6539, "이즈의 대성배", "Great Isz Chalice"},
    {6530, 4, 6530, 65, gp_6530, "이즈의 범성배", "Isz Root Chalice"},
    {6532, 4, 6532, 60, gp_6532, "불길한 이즈의 범성배", "Sinister Isz Root Chalice"},
};
#define K_GPOOL_N ((int)(sizeof k_gpool / sizeof k_gpool[0]))
/* 0.3: the menu offers FOUR chalices (the families of GPool.family: 1 Pthumeru incl. the Defiled chalices, 2 Hintertomb, 3 Loran, 4 Isz). Depth, sinister and the offerings are all inside the family:
 * every roll picks one member chalice of the family (its design pool, doping row and groups) and, family_curse_pct(level) percent of the time, the +1,000,000 curse variant of the designs. */
/* 0.3.10: how often a family roll uses the curse variant of the designs, by the gem level T (the player's numbers, not game data): level 17+ always, 12-16 half the time, below that a quarter (the Defiled chalice is always cursed) */
static int family_curse_pct(int T) { return T >= 17 ? 100 : T >= 12 ? 50 : 25; }
static int g_force_curse = 0; /* this roll uses the curse variant (family choice) */
static int g_chal = -1;      /* the chosen chalice: an index of k_gpool, -1 = no choice (the old rule: every chalice, template chance of the drop tables) */
static int g_chal_prof = -1; /* the k_prof index of its profile (doping row, effect groups, curse); -1 with no choice */
static void fill_gem_page(void) {
    static char shp[48], lvs[16], nm[6][170], lb[6][40], ch[6][340], lch[40], sch[100], ky[6][8], hp[6][200], llab[40], slab[64], lhelp[160], shelp[160];
    static BbOption r[32];
    uint64_t oa;
    int32_t mask, ef[6];
    size_t n = 0;
    apply_language();
    gem_read(&oa, &mask, ef);
    const int mkon = oa && g_mk_h && g_mk_h == g_sel && mask == g_mk_mask && memcmp(ef, g_mk_e, sizeof g_mk_e) == 0; /* 0.3.9: the last roll's [OOS] / [OOE] marks apply only to the gem as that roll left it */
    snprintf(shp, sizeof shp, "%s", oa ? shape_disp(shape_name(mask)) : T("(gone: refresh the list)", "(없음: 목록을 새로고침하세요)"));
    {
        int lv = -1;
        for (int k = 0; k < 6 && lv < 0; ++k) if (ef[k] != -1) lv = ef[k] % 100;
        if (oa && lv >= 0) snprintf(lvs, sizeof lvs, "Lv %d", lv); else snprintf(lvs, sizeof lvs, "-");
    }
    {
        int blo = 0, bhi = 0;
        char bs[16] = "";
        if (oa && roll_band(ef, &blo, &bhi)) snprintf(bs, sizeof bs, "(%d-%d) ", blo, bhi); /* 0.10.32: the level band in front of the label */
        snprintf(llab, sizeof llab, "%s%s%s", g_lock_level ? T("[Locked] ", "[잠금] ") : "", bs, T("Level", "레벨"));
    }
    snprintf(lch, sizeof lch, "%s|%s ", lvs, lvs);
    snprintf(lhelp, sizeof lhelp, "%s: %s", lvs, T("press to lock / unlock the effects' levels.", "눌러서 효과 레벨을 잠그거나 풉니다."));
    /* 0.3.4: the roll button is always the top row */
    r[n++] = (BbOption){BB_OPT_ACTION | BB_OPT_LIVE | BB_OPT_CONFIRM, "roll", T("Roll the dice", "주사위 굴리기"), roll_help(ef), 0, 0, 0, 0};
    r[n++] = (BbOption){BB_OPT_INFO, "level", llab, 0, lvs, 0, 0, 0};
    snprintf(slab, sizeof slab, "%s%s%s", g_lock_shape ? T("[Locked] ", "[잠금] ") : "", (mkon && g_mk_oos) ? "[OOS] " : "", T("Shape", "모양"));
    snprintf(sch, sizeof sch, "%s|%s ", shp, shp);
    snprintf(shelp, sizeof shelp, "%s: %s", shp, T("press to lock / unlock the shape.", "눌러서 모양을 잠그거나 풉니다."));
    r[n++] = (BbOption){BB_OPT_INFO, "shape", slab, 0, shp, 0, 0, 0};
    for (int k = 0; k < 6; ++k) {
        if (ef[k] == -1) continue;
        char t[120];
        effect_name(ef[k], t, sizeof t);
        const int c = ef[k] >= 1000000 ? -1 : effect_class(ef[k]);
        snprintf(nm[k], sizeof nm[k], "%s", t[0] ? t : "-");
        pad_value(nm[k], sizeof nm[k]);
        char rg[80];
        rg[0] = 0;
        if (c >= 0 && t[0] && !effect_range_real(ef, k, rg, sizeof rg)) effect_range(ef[k], rg, sizeof rg);
        snprintf(hp[k], sizeof hp[k], "%s%s%s", t[0] ? t : "-", rg, c == 2 ? "  [curse]" : ""); /* the help line: the effect's own text + (min~max at this level) */
        /* a button row shows no value column (0.10.5 test: blank), so the effect text goes into the label itself */
        snprintf(lb[k], sizeof lb[k], "%s%s%s", (c >= 0 && g_lock[c]) ? T("[Locked] ", "[잠금] ") : "", (mkon && g_mk_ooe[k]) ? "[OOE] " : "", c == 2 ? T("Curse", "저주") : T("Effect", "효과"));
        if (c != 2) { const size_t ll = strlen(lb[k]); snprintf(lb[k] + ll, sizeof lb[k] - ll, " %d", k + 1); }
        if (ef[k] >= 0 && ef[k] < 1000000) { const size_t ll = strlen(lb[k]); snprintf(lb[k] + ll, sizeof lb[k] - ll, " (%d)", (int)(ef[k] / 100 % 10)); } /* 0.10.15: the rating band (the last digit of the kind) in the label: "Effect 1 (5)" */
        /* CHOICE row with two identical-looking choices: the value column shows the text between < >, left/right changes it and so calls on_opt, which toggles the lock */
        snprintf(ch[k], sizeof ch[k], "%s|%s ", nm[k], nm[k]); /* the padded text (as 0.9.0-0.10.4), so the game draws it small and whole */
        if (g_debug) api->log("gem_chalice: name effect %d -> '%s'", (int)ef[k], t);
        snprintf(ky[k], sizeof ky[k], "e%d", k);
        r[n++] = (BbOption){BB_OPT_INFO, ky[k], lb[k], hp[k], nm[k], 0, 0, 0};
    }
    roll_rows(ef, r, &n); /* 0.10.32: the one cost row under the effects */
    if (oa) {
        /* 0.10.16: ONE lock choice + ONE button, like "Change shape to" + "모양 바꾸기": left / right picks what to lock (Level, Shape, the gem's effects),
         * the button below locks / unlocks the picked one (an ACTION row without a yes/no dialog: the press sound works on it). A locked one has "[잠금]" in its label. */
        static char lchoices[120], lchoices_d[200], lsel_d[32];
        int has[3] = {0, 0, 0}, nch = 0;
        lchoices[0] = 0;
        nch += snprintf(lchoices + nch, sizeof lchoices - (size_t)nch, "Level|Shape");
        for (int k = 0; k < 6; ++k) {
            if (ef[k] < 0 || ef[k] >= 1000000) continue;
            const int c = effect_class(ef[k]);
            if (c < 0 || c > 2 || has[c]) continue;
            has[c] = 1;
            if (c == 2) nch += snprintf(lchoices + nch, sizeof lchoices - (size_t)nch, "|Curse");
            else nch += snprintf(lchoices + nch, sizeof lchoices - (size_t)nch, "|Effect %d", k + 1);
        }
        {
            int found = 0;
            const char* q = lchoices;
            while (*q) {
                const char* e = strchr(q, '|');
                const size_t l = e ? (size_t)(e - q) : strlen(q);
                if (strlen(g_lsel) == l && strncmp(g_lsel, q, l) == 0) found = 1;
                q += l + (e ? 1 : 0);
                if (!e) break;
            }
            if (!found) snprintf(g_lsel, sizeof g_lsel, "Level");
        }
        { /* 0.10.30: the same choices in the game's language */
            lchoices_d[0] = 0;
            const char* q = lchoices;
            while (*q) {
                const char* e = strchr(q, '|');
                const size_t l = e ? (size_t)(e - q) : strlen(q);
                char tok[24], d[32];
                snprintf(tok, sizeof tok, "%.*s", (int)l, q);
                ltarget_disp(tok, d, sizeof d);
                const size_t o = strlen(lchoices_d);
                snprintf(lchoices_d + o, sizeof lchoices_d - o, "%s%s", o ? "|" : "", d);
                q += l + (e ? 1 : 0);
                if (!e) break;
            }
            ltarget_disp(g_lsel, lsel_d, sizeof lsel_d);
        }
        r[n++] = (BbOption){BB_OPT_CHOICE | BB_OPT_LIVE, "ltarget", T("Lock", "잠금"), T("Left / right picks what to lock; then press the row below.", "좌우로 잠글 것을 고른 뒤 아래 줄을 누르세요."), lsel_d, 0, 0, lchoices_d};
        r[n++] = (BbOption){BB_OPT_ACTION | BB_OPT_LIVE, "lapply", T("Apply lock", "잠금 적용"), T("Locks or unlocks the one picked above. A locked one has [Locked] in front of its name.", "위 줄에서 고른 것을 잠그거나 풉니다. 잠긴 것은 이름 앞에 [잠금]이 붙습니다."), 0, 0, 0, 0};
    }
    api->panel_rows("gem_chalice", k_gem_page[g_fam_sel < 0 ? 0 : g_fam_sel], r, n);
}

static void update_gem_page(void) { fill_gem_page(); }

static void set_shape(int32_t m) {
    const uint64_t oa = sel_obj();
    if (!oa) {
        api->log("gem_chalice: shape change refused: the gem is gone or the list is stale (handle 0x%08x)", (unsigned)g_sel);
        msg_t("Gem not found: refresh the list", "혈석을 찾을 수 없음: 목록을 새로고침하세요", 3.0f);
        return;
    }
    int32_t before = 0, after = 0;
    rd(oa + 0x1c, &before, 4);
    const int rc = put32(oa + 0x1c, m);
    rd(oa + 0x1c, &after, 4);
    api->log("gem_chalice: shape handle 0x%08x obj 0x%llx %d -> %d (write rc %d, now %d)", (unsigned)g_sel, (unsigned long long)oa, (int)before, (int)m, rc, (int)after);
    msg_t(after == m ? "Shape changed (refresh the list to see it)" : "Shape write did not stick", after == m ? "모양을 바꿨습니다 (목록을 새로고침하면 보입니다)" : "모양 변경이 적용되지 않았습니다", 3.0f);
    update_gem_page();
}

/* ---- the dice: the pool is every real gem the game holds right now (its own kinds, so nothing is invented) ---- */
/* WHAT "THE GAME ALLOWS" MEANS HERE, AND WHAT IT DOES NOT.
 * There is no official FromSoftware / Sony reference for blood gem rolls: the links below are community wikis and guides.
 *   https://bloodborne.wiki.fextralife.com/Blood+Gems  - rating 1-20; a gem has up to 3 effects; "not every combination of 3 effects is possible".
 *   https://gameranx.com/updates/id/27660/article/bloodborne-how-to-farm-the-best-blood-gems-guide  - sample values per rating (e.g. Rating 17/18/19 = 25.3% / 26.3% / 27.2%).
 *   https://bloodborne.wiki.fextralife.com/FIRE+BLOOD+GEMSTONE (and the BOLT / Warm Damp / PULSING pages)  - per-effect tables: the number in the name is a rating band,
 *     (1) 1-4, (2) 5-7, (3) 8-10, (4) 11-13, (5) 14-16, (6) 17-19, Abyssal 20. Community-edited: some cells disagree between pages.
 *   https://bloodborne.fandom.com/wiki/Blood_Gems  - Gemstone (1)-(3) rating 1-10, Damp (4)-(6) rating 11-19, Abyssal rating 20.
 * What this roll guarantees: every effect id it writes is a kind that a real gem in memory carries, in the same class (main / other / curse), at a level
 * that has a row in the game's GemeffectParam (so its text and value come from the game). What it does NOT guarantee: that the COMBINATION of
 * effects on one gem is one the game itself would ever drop (the wiki says some combinations are impossible), nor the wiki's per-rating caps. */
/* 0.10.22: the fixed level band of level L */
static void level_band(int L, int* lo, int* hi) {
    static const int b[6][2] = {{5, 7}, {8, 9}, {10, 12}, {13, 14}, {15, 17}, {18, 20}}; /* 0.11.0: band 1-4 removed, a lower gem rolls in 5-7 */
    for (int i = 0; i < 6; ++i) if (L <= b[i][1]) { *lo = b[i][0]; *hi = b[i][1]; return; }
    *lo = 18; *hi = 20;
}
#define FAMN 80
/* The game's own pool, read from its tables at run time (nothing typed in by hand):
 *   GemCategoryParam: one row per (family, rating band) of an effect: excludeGroupId = the family ("no duplicate effects on gems", the
 *     Hex Research "GemCategory" sheet), isNegative = a curse, cateGroupId / id = the band 1..6 (id % 1000 = band * 100).
 *   GemeffectParam: an effect row's second field is the id of its GemCategory row; its id / 100 is the effect kind, id % 100 the level 1-20.
 * So every kind the game can put on a gem with random effects, by class (0 main = 4-digit kind, 1 other, 2 curse) and band, comes from
 * these two tables. The sheet's rarity (manifestRate) and the dungeon's slot types are NOT used: every family is equally likely. */
typedef struct { int ser, excl, kind[7]; } Fam; /* kind[1..6]: the effect kind of rating band 1..6, 0: none */
static Fam g_fam[3][FAMN];
static int g_fn[3];
static uint64_t g_rng;
static uint32_t g_base_h; static uint64_t g_base_oa; static int32_t g_base_mask, g_last_mask; /* 0.11.18: the shape a gem's rolls are pooled by (its BASE shape) survives an OOS: after radial -> triangle the next roll still uses the radial pool */
static unsigned g_rolls;

static uint32_t rnd(void) {
    g_rng ^= g_rng << 13;
    g_rng ^= g_rng >> 7;
    g_rng ^= g_rng << 17;
    return (uint32_t)(g_rng >> 32);
}
static int rnd_range(int lo, int hi) { return lo + (int)(rnd() % (uint32_t)(hi - lo + 1)); }
/* 0.10.19: THE LEVEL WINDOW. The game gives one gem one window: GemDropDoping row min..max plus the GemGen row's offset; every effect takes a level in it
 * (uniform). A roll picks one GemDropDoping row of the 6100..6539 family (tiers 5-7, 7-9, 10-12, 12-14, 15-17: shallow and deep chalices both) and the template. */
typedef struct { int id, mn, mx; float mul[6]; } Dop;
static Dop g_dop[160];
static int g_ndop;
static int g_win, g_wmin, g_wmax; /* in force during a natural roll */
static int g_dop_pick, g_tpl_pick;
static void build_dop(void) {
    static uint32_t ids[400];
    size_t ne = 0;
    if (g_ndop > 0) return;
    if (api->param_ids("GemDropDopingParam", ids, 400, &ne) != 0 || ne == 0 || ne > 400) return;
    for (size_t i = 0; i < ne && g_ndop < 160; ++i) {
        if (ids[i] < 6100 || ids[i] >= 6600) continue;
        size_t n = 0;
        const int32_t* r = (const int32_t*)api->param_row("GemDropDopingParam", ids[i], &n);
        if (!r || n < 0x28) continue;
        Dop d;
        d.id = (int)ids[i]; d.mn = r[0]; d.mx = r[1];
        for (int q = 0; q < 6; ++q) memcpy(&d.mul[q], &r[4 + q], 4);
        g_dop[g_ndop++] = d;
    }
    api->log("gem_chalice: doping rows %d (6100-6539)", g_ndop);
}
static int roll_level(int base) {
    if (g_win) return rnd_range(g_wmin, g_wmax); /* base +-3, from the floor (or the base when it is lower) to 20 */
    int lo, hi;
    level_band(base, &lo, &hi); /* 0.10.22: the fallback roll also stays in the gem's band */
    return rnd_range(lo, hi);
}

static void build_pool(void) {
    static uint32_t eff[20000];
    static int built;
    size_t ne = 0;
    if (built) return;
    if (api->param_ids("GemeffectParam", eff, 20000, &ne) != 0 || ne == 0 || ne > 20000) return; /* not loaded yet: try again at the next refresh / roll */
    memset(g_fam, 0, sizeof g_fam);
    memset(g_fn, 0, sizeof g_fn);
    for (size_t i = 0; i < ne; ++i) {
        const uint32_t id = eff[i];
        if (id < 100 || id >= 1000000 || id % 100 != 1) continue; /* the level 1 row of each kind says which category the kind belongs to */
        size_t n = 0, cn = 0;
        const int32_t* er = (const int32_t*)api->param_row("GemeffectParam", id, &n);
        if (!er || n < 8) continue;
        const uint32_t cid = (uint32_t)er[1];
        if (cid < 1000 || cid >= 1000000 || cid % 100 != 0 || cid % 1000 < 100 || cid % 1000 > 600) continue;
        const int32_t* cr = (const int32_t*)api->param_row("GemCategoryParam", cid, &cn);
        if (!cr || cn < 24) continue;
        const int kind = (int)(id / 100), band = (int)(cid % 1000) / 100;
        const int neg = cr[5] & 1, excl = cr[4];
        const int c = neg ? 2 : (kind >= 1000 ? 0 : 1);
        const int ser = (int)(cid / 1000);
        int f = -1;
        for (int j = 0; j < g_fn[c]; ++j) if (g_fam[c][j].ser == ser) { f = j; break; }
        if (f < 0) {
            if (g_fn[c] >= FAMN) continue;
            f = g_fn[c]++;
            g_fam[c][f].ser = ser;
            g_fam[c][f].excl = excl;
        }
        g_fam[c][f].kind[band] = kind;
    }
    api->log("gem_chalice: pool from the game's tables: main %d other %d curse %d families", g_fn[0], g_fn[1], g_fn[2]);
    if (g_fn[0] && g_fn[1] && g_fn[2]) built = 1;
}

static int excl_of_kind(int kind) { /* the family (excludeGroupId) a kind belongs to, -1 when it is in no category (a fixed gem's own effect) */
    for (int c = 0; c < 3; ++c)
        for (int f = 0; f < g_fn[c]; ++f)
            for (int b = 1; b <= 6; ++b)
                if (g_fam[c][f].kind[b] == kind) return g_fam[c][f].excl;
    return -1;
}

/* The family of an effect, for "no two effects of one family on a gem": the game's own text without its value and without a trailing 상승 / 하락,
 * plus whether the value is a percent. Main, other and curse effects of one family (stamina, physical percent, ...) share one family. */
static int ends_ci(const char* a, const char* b) { /* a equals b, ASCII letters in any case (b is lower case) */
    for (; *b; ++a, ++b) { const char c = (*a >= 'A' && *a <= 'Z') ? (char)(*a + 32) : *a; if (c != *b) return 0; }
    return *a == 0;
}
static void fam_key(int32_t id, char* out, size_t cap) {
    char t[120];
    effect_name(id, t, sizeof t);
    if (!t[0]) { snprintf(out, cap, "#%d", (int)(id / 100)); return; }
    int pct = 0;
    char* p = strstr(t, " (");
    if (p) { pct = strchr(p, '%') != 0; *p = 0; }
    /* 0.3.6: the trailing "up / down" word in the game's language: Korean 상승 / 하락, English Up / Down (any case); another language is left as it is */
    static const char* const suf[4] = {" 상승", " 하락", " up", " down"};
    const size_t l = strlen(t);
    for (int i = 0; i < 4; ++i) {
        const size_t sl = strlen(suf[i]);
        if (l >= sl && (i < 2 ? strcmp(t + l - sl, suf[i]) == 0 : ends_ci(t + l - sl, suf[i]))) { t[l - sl] = 0; break; }
    }
    snprintf(out, cap, "%s|%d", t, pct);
}

static int fam_dup(int32_t id, const int32_t* e, int skip) { /* is the family of id already among the effects e[], not counting slot skip? */
    char a[120], b[120];
    fam_key(id, a, sizeof a);
    for (int j = 0; j < 6; ++j) {
        if (j == skip || e[j] < 0 || e[j] >= 1000000) continue;
        fam_key(e[j], b, sizeof b);
        if (strcmp(a, b) == 0) return 1;
    }
    return 0;
}

/* The value text inside the last " (...)" of an effect text: "물리 공격력 상승 (+28.1%)" -> "+28.1%". */
static int value_of(const char* t, char* out, size_t cap) {
    const char* p = 0;
    for (const char* q = strstr(t, " ("); q; q = strstr(q + 1, " (")) p = q;
    if (!p) return 0;
    snprintf(out, cap, "%s", p + 2);
    const size_t l = strlen(out);
    if (l && out[l - 1] == ')') out[l - 1] = 0;
    return out[0] != 0;
}

/* " (min~max)": the same kind of effect (same family and role) at THIS level, in the weakest and the strongest rating band a gem can carry:
 * main bands 2..6, other 1..5, curse 1..2 (the bands the game's gem templates use, see 0.10.11), widened to the effect's own band. Empty for effects in no family. */
/* " (min~max)" over the bands in `mask` (bit q = band q) of family f of class c, at level L: the weakest and strongest VALUE (by size), 0.10.13: not the two end bands */
static void range_bands(int c, int f, int L, unsigned mask, char* out, size_t cap) {
    char va[48] = "", vb[48] = "";
    double mn = 1e30, mx = -1e30;
    out[0] = 0;
    for (int q = 1; q <= 6; ++q) {
        char tq[120], vq[48];
        if (!(mask & (1u << q)) || !g_fam[c][f].kind[q]) continue;
        effect_name(g_fam[c][f].kind[q] * 100 + L, tq, sizeof tq);
        if (!value_of(tq, vq, sizeof vq)) continue;
        const char* nq = vq;
        if (*nq == '+' || *nq == '-') ++nq;
        else if ((unsigned char)nq[0] == 0xE2 && (unsigned char)nq[1] == 0x88 && (unsigned char)nq[2] == 0x92) nq += 3; /* U+2212 minus */
        const double m = atof(nq); /* the size of the value (the sign is the same for every band of one family) */
        if (m < mn) { mn = m; snprintf(va, sizeof va, "%s", vq); }
        if (m > mx) { mx = m; snprintf(vb, sizeof vb, "%s", vq); }
    }
    if (!va[0] || !vb[0] || strcmp(va, vb) == 0) return;
    snprintf(out, cap, "  (%.40s~%.40s)", va, vb);
}

/* The wide range (0.10.13): every band a gem can carry for the role: main bands 2..6, other 1..5, curse 1..2, widened to the effect's own band. Used when the gem
 * does not fit any template (see effect_range_real). Empty for effects in no family. */
static void effect_range(int32_t id, char* out, size_t cap) {
    static const int lo_b[3] = {2, 1, 1}, hi_b[3] = {6, 5, 2};
    out[0] = 0;
    if (id < 0 || id >= 1000000) return;
    build_pool();
    const int kind = id / 100, L = id % 100;
    for (int c = 0; c < 3; ++c)
        for (int f = 0; f < g_fn[c]; ++f)
            for (int b = 1; b <= 6; ++b) {
                if (g_fam[c][f].kind[b] != kind) continue;
                int lo = lo_b[c], hi = hi_b[c];
                if (b < lo) lo = b;
                if (b > hi) hi = b;
                unsigned mask = 0;
                for (int q = lo; q <= hi; ++q) mask |= 1u << q;
                range_bands(c, f, L, mask, out, cap);
                return;
            }
}

/* A kept (locked) effect follows the gem's level: the same kind (so the same tier), the level written into its id. Same id when the game has no such row. */
static int relevel_id(int id, int L) {
    const int id2 = (id / 100) * 100 + L;
    return api->param_row("GemeffectParam", (uint32_t)id2, 0) ? id2 : id;
}

/* The kind of a family has six rating bands (the last digit of the kind); the band is a TIER of the value, not the level: at level 20 a physical % effect is
 * 5.4 / 12.2 / 18.9 / 27.0 / 29.7 / 33.8 % for bands 1-6, and the Arcanist "Gem Values" sheet's P0 / P1 / P2 are the bands 6 / 5 / 4 (33.8 / 29.7 / 27.0 there too),
 * S1 / S2 the bands 1 / 2 of the flat effects. The 33 gems of a real save (before any roll) carried: main band 4 x19, 5 x9, 6 x5; other band 1 x8, 4 x4; curse band 2 x27,
 * 5 x3, at any level 13-20. So a roll draws the band by the role, near those counts, and never by the level (that gave +90 arcane / -168 durability, values no gem has). */
static int pick_band(int c) {
    const int r = (int)(rnd() % 100u);
    if (c == 0) return r < 6 ? 2 : r < 16 ? 3 : r < 62 ? 4 : r < 94 ? 5 : 6;      /* main: shares of the game's templates 6/10/46/32/6 % */
    if (c == 1) return r < 64 ? 1 : r < 72 ? 2 : r < 73 ? 3 : r < 92 ? 4 : 5;     /* other: 64/8/1/19/8 % */
    return r < 17 ? 1 : 2;                                                        /* curse: band 1 17% / band 2 83% */
}

/* One effect of class c for a gem: a random family, a level base +-3 (1-20), the kind of that level's rating band, not a family already on the gem
 * (same excludeGroupId, or the same text-family as before) and an id that GemeffectParam has. -1 when none was found. */
static int pick_fam_id(int c, int base_level, const int32_t* e, int fixed) { /* fixed: the level is base_level itself (the level lock) */
    if (!g_fn[c]) return -1;
    for (int t = 0; t < 32; ++t) {
        const Fam* f = &g_fam[c][rnd() % (unsigned)g_fn[c]];
        const int L = fixed ? base_level : roll_level(base_level);
        int kind = f->kind[pick_band(c)];
        for (int b = 1; b <= 6 && !kind; ++b) kind = f->kind[b];
        if (!kind) continue;
        const int id = kind * 100 + L;
        if (!api->param_row("GemeffectParam", (uint32_t)id, 0)) continue;
        int clash = 0;
        for (int j = 0; j < 6 && !clash; ++j)
            if (e[j] >= 0 && e[j] < 1000000 && f->excl > 0 && excl_of_kind(e[j] / 100) == f->excl) clash = 1;
        if (clash || fam_dup(id, e, -1)) continue;
        return id;
    }
    return -1;
}

/* ---- natural gems: the game's own templates (GemGenParam) ----
 * A template row has up to 6 effect slots: type 1 = one effect id, 2 = one category id, 3 = every category with that cateGroupId, 4 = every category with that
 * directionalId (the int fields: +0x28 gemRankDoping, then 4 ints per slot from index 11: type, param, manifestRate, negativizeRate). Only rows with exactly one main, one
 * other and one curse slot are used (a roll always gives three effects), and their ID is >= 100000 (the smaller ones are the developers' test rows). */
#define NCAT 512
#define NTPL 1100
#define SECOND_OTHER 0 /* 0.11.2: 1 = a plain template's second "other" slot is rolled (main + 2 other); 0 = not (what the player has seen) */
#define TCAND 64
typedef struct { int cid, c, f, band, dir, grp, excl; float w; int hg; } Cat; /* w: GemCategory manifestRate, hg: holygrailTypeGroup (OOE weight) */
typedef struct { int n[3]; int16_t cand[3][TCAND]; int off; float sw[6]; int id; float w; int kind; /* 0 normal, 1 circle-only, 2 droplet-only */ int fix[3]; int fxid[3]; /* 0.3: the effect id of a slot that names ONE effect which has no rating-band category (0 = none) */ /* the level of a slot that names one effect (type 1), else 0 */ int n2; int16_t cand2[TCAND]; /* 0.11.1: a SECOND "other" slot (the game's plain 52xxx / 53xxx rows have main + two other slots; the curse variant turns the second into the curse) */ } Tpl; /* id: the GemGen row, w: its pick weight (0.10.20) */ /* off: the GemGen row's level offset (+0x28), sw: its shape weights (+0x10) */
static Cat g_cat[NCAT];
static int g_ncat;
static Tpl g_tpl[NTPL];
static int g_ntpl;

static int cat_index(int cid) {
    for (int i = 0; i < g_ncat; ++i) if (g_cat[i].cid == cid) return i;
    return -1;
}

static void build_tpl(void) {
    static uint32_t ids[4000];
    static int built;
    size_t ne = 0;
    if (built || !g_fn[0] || !g_fn[1] || !g_fn[2]) return;
    g_ncat = 0;
    g_ntpl = 0;
    if (api->param_ids("GemCategoryParam", ids, 4000, &ne) != 0 || ne == 0 || ne > 4000) return;
    for (size_t i = 0; i < ne && g_ncat < NCAT; ++i) {
        const uint32_t id = ids[i];
        if (id < 1000 || id >= 1000000 || id % 100 != 0 || id % 1000 < 100 || id % 1000 > 600) continue;
        size_t n = 0;
        const int32_t* cr = (const int32_t*)api->param_row("GemCategoryParam", id, &n);
        if (!cr || n < 24) continue;
        int fc = -1, ff = -1;
        for (int c = 0; c < 3 && fc < 0; ++c)
            for (int f = 0; f < g_fn[c]; ++f) if (g_fam[c][f].ser == (int)(id / 1000)) { fc = c; ff = f; break; }
        if (fc < 0) continue;
        float cw = 0;
        memcpy(&cw, &cr[1], 4);
        g_cat[g_ncat++] = (Cat){(int)id, fc, ff, (int)(id % 1000) / 100, cr[2], cr[3], cr[4], cw, (cr[5] >> 7) & 0x7f};
    }
    static int gid[2048];
    static double gw[2048];
    int ng = 0;
    { /* 0.11.0: the drop table first (ItemLotParam: 8 item ids at +0, 8 item kinds at +32 (8 = gem), 8 u16 chances at +64): which GemGen rows are really dropped, and how often */
        static uint32_t lots[12000];
        size_t nl = 0;
        if (api->param_ids("ItemLotParam", lots, 12000, &nl) == 0 && nl > 0 && nl <= 12000) {
            for (size_t i = 0; i < nl; ++i) {
                size_t n = 0;
                const uint8_t* r = (const uint8_t*)api->param_row("ItemLotParam", lots[i], &n);
                if (!r || n < 80) continue;
                for (int sl = 0; sl < 8; ++sl) {
                    int32_t item, kind;
                    uint16_t bp;
                    memcpy(&item, r + 4 * sl, 4); memcpy(&kind, r + 32 + 4 * sl, 4); memcpy(&bp, r + 64 + 2 * sl, 2);
                    if (kind != 8 || item <= 0 || bp == 0) continue;
                    int f = -1;
                    for (int q = 0; q < ng; ++q) if (gid[q] == item) { f = q; break; }
                    if (f < 0 && ng < 2048) { gid[ng] = item; gw[ng] = 0; f = ng++; }
                    if (f >= 0) gw[f] += bp;
                }
            }
        }
        if (ng == 0) return; /* no drop table loaded yet: try again later */
    }
    if (api->param_ids("GemGenParam", ids, 4000, &ne) != 0 || ne == 0 || ne > 4000) return;
    int32_t cneg_v[32];
    int cneg_n[32], ncneg = 0;
    for (size_t i = 0; i < ne && g_ntpl < NTPL; ++i) {
        const uint32_t id = ids[i];
        const int base_id = (int)(id % 1000000u);
        if (base_id < 100 || base_id >= 980000) continue; /* dev / test rows (inference) */
        if (id >= 2000000u) continue; /* the +2,000,000 variant is not used (same slots as +1,000,000; no chalice has it) */
        double lw = 0;
        for (int q = 0; q < ng; ++q) if (gid[q] == base_id) { lw = gw[q]; break; }
        if (lw <= 0) continue; /* not in any drop lot */
        size_t n = 0;
        const int32_t* r = (const int32_t*)api->param_row("GemGenParam", id, &n);
        if (!r || n < 132) continue;
        Tpl t;
        char tpl_log[400];
        tpl_log[0] = 0;
        memset(&t, 0, sizeof t);
        t.id = (int)id;
        t.w = (float)lw;
        t.off = (int8_t)(r[10] & 0xff);
        for (int q = 0; q < 6; ++q) memcpy(&t.sw[q], &r[4 + q], 4);
        { /* 0.11.0: the game's circle-only / droplet-only rows (only that shape has a weight) */
            int pos = 0, only = -1;
            for (int q = 0; q < 6; ++q) if (q != 4 && t.sw[q] > 0) { ++pos; only = q; }
            t.kind = (pos == 1 && only == 3) ? 1 : (pos == 1 && only == 5) ? 2 : 0;
        }
        int seen[3] = {0, 0, 0}, bad = 0, slots = 0;
        for (int s = 0; s < 6 && !bad; ++s) {
            const int type = r[11 + 4 * s], p = r[12 + 4 * s];
            if (type == 0) continue;
            int cs[TCAND], nc = 0, role = -1;
            for (int a = 0; a < g_ncat && !bad; ++a) {
                int hit = 0;
                if (type == 2) hit = g_cat[a].cid == p;
                else if (type == 3) hit = g_cat[a].grp == p;
                else if (type == 4) hit = g_cat[a].dir == p;
                else if (type == 1) {
                    size_t en = 0;
                    const int32_t* er = (const int32_t*)api->param_row("GemeffectParam", (uint32_t)p, &en);
                    hit = er && en >= 8 && g_cat[a].cid == er[1];
                }
                if (!hit) continue;
                if (role >= 0 && role != g_cat[a].c) bad = 1; /* a slot that mixes main / other / curse: not a clean template */
                role = g_cat[a].c;
                if (nc >= TCAND) bad = 1; else cs[nc++] = a;
            }
            if (!bad && nc == 0 && type == 1 && p >= 1000000) { bad = 1; break; } /* 0.3.8: a 7-digit effect is a Caryll rune effect (see the gem list: runes have only 7-digit effects), not a blood gem effect: such a design (the 27 fixed-effect rows 100203 ... 103105) is a RUNE drop and is never rolled onto a blood gem. */
            if (!bad && nc == 0 && type == 1) { /* 0.3: a slot that names ONE effect whose category is no rating band (e.g. effect 1102002 -> category 1000002): the game's fixed-effect gems. Before 0.3 these 27 designs were dropped. The effect is used as it is. */
                size_t fn = 0;
                const int32_t* fr = (const int32_t*)api->param_row("GemeffectParam", (uint32_t)p, &fn);
                const int frole = !seen[0] ? 0 : !seen[1] ? 1 : -1;
                if (fr && fn >= 8 && frole >= 0) {
                    seen[frole] = 1; ++slots;
                    t.fix[frole] = p % 100; t.fxid[frole] = p; t.n[frole] = 0;
                    continue;
                }
            }
            if (bad || nc == 0 || role < 0) { bad = 1; break; }
            if (seen[role]) { /* 0.11.1: only a second "other" slot is allowed */
                if (role != 1 || t.n2 > 0) { bad = 1; break; }
                t.n2 = nc;
                for (int k = 0; k < nc; ++k) t.cand2[k] = (int16_t)cs[k];
                continue;
            }
            seen[role] = 1;
            ++slots;
            { /* 0.10.33: log the slot's raw numbers */
                const int32_t mi = r[11 + 4 * s + 2], ni = r[11 + 4 * s + 3];
                float mf, nf;
                memcpy(&mf, &mi, 4); memcpy(&nf, &ni, 4);
                snprintf(tpl_log + strlen(tpl_log), sizeof tpl_log - strlen(tpl_log), " | s%d role %d type %d param %d man 0x%x/%g neg 0x%x/%g", s, role, type, p, (unsigned)mi, (double)mf, (unsigned)ni, (double)nf);
                if (role == 2) { int k; for (k = 0; k < ncneg; ++k) if (cneg_v[k] == ni) { ++cneg_n[k]; break; } if (k == ncneg && ncneg < 32) { cneg_v[ncneg] = ni; cneg_n[ncneg++] = 1; } }
            }
            if (type == 1) t.fix[role] = p % 100; /* the slot names one effect: its level is fixed by the game */
            t.n[role] = nc;
            for (int k = 0; k < nc; ++k) t.cand[role][k] = (int16_t)cs[k];
        }
        if (bad || !seen[0]) continue; /* 0.11.0: a main effect is needed; other and curse are optional (the curse comes with the chalice's +1,000,000 variant) */
        if (g_debug) api->log("gem_chalice: TPL %d%s", (int)id, tpl_log);
        g_tpl[g_ntpl++] = t;
    }
    for (int k = 0; k < ncneg; ++k) { /* 0.10.33: the distinct curse-slot negativizeRate values */
        float nf;
        memcpy(&nf, &cneg_v[k], 4);
        api->log("gem_chalice: TPLNEG curse slot negativizeRate 0x%x (%g as float) on %d templates", (unsigned)cneg_v[k], (double)nf, cneg_n[k]);
    }
    api->log("gem_chalice: template weights = drop-table chance of %d gem rows (0.11.0: no uniform half)", ng);
    api->log("gem_chalice: natural templates %d (of the game's gem rows), categories %d", g_ntpl, g_ncat);
    if (g_ntpl > 0) built = 1;
}

static int cat_to_id(int ci, int L) { /* the effect id of category ci at level L, -1 when the game has no such row */
    const Cat* a = &g_cat[ci];
    const int kind = g_fam[a->c][a->f].kind[a->band];
    if (!kind) return -1;
    const int id = kind * 100 + L;
    return api->param_row("GemeffectParam", (uint32_t)id, 0) ? id : -1;
}

static int id_to_cat(int id, int c) { /* the category of an effect id of class c, -1 when it is in none */
    const int kind = id / 100;
    for (int f = 0; f < g_fn[c]; ++f)
        for (int b = 1; b <= 6; ++b)
            if (g_fam[c][f].kind[b] == kind) return cat_index(g_fam[c][f].ser * 1000 + b * 100);
    return -1;
}

/* One natural roll: lk[c] = the effect of class c is locked (old[c] is its id), T = the gem's level, fx0 = the level lock is on for the main effect.
 * Returns 1 and the three ids in out[], or 0 when no template fits the locked effects. */
static int pick_cand_w(const Tpl* tp, int c, const int* chal) {
    double w[TCAND], sum = 0, wi = 0, wo = 0;
    char in[TCAND];
    for (int k = 0; k < tp->n[c]; ++k) {
        const Cat* a = &g_cat[tp->cand[c][k]];
        double m = 1;
        in[k] = 0;
        for (int j = 0; j < 5; ++j) if (chal[j] && chal[j] == a->hg) { m = 100; in[k] = 1; }
        w[k] = (a->w > 0 ? a->w : 0.0001) * m;
        if (in[k]) wi += w[k]; else wo += w[k];
    }
    if (g_oddsup) boost_out(w, in, tp->n[c], wi, wo); /* 0.3.7: the outside share of a mixed slot is at least OOE_TARGET_PCT % */
    for (int k = 0; k < tp->n[c]; ++k) sum += w[k];
    double x = (double)(rnd() % 1000000u) / 1000000.0 * sum;
    for (int k = 0; k < tp->n[c]; ++k) { if (x < w[k]) return k; x -= w[k]; }
    return tp->n[c] - 1;
}

static int pick_cand2_w(const Tpl* tp, const int* chal) { /* 0.11.1: the same weighing for the second "other" slot */
    double w[TCAND], sum = 0, wi = 0, wo = 0;
    char in[TCAND];
    for (int k = 0; k < tp->n2; ++k) {
        const Cat* a = &g_cat[tp->cand2[k]];
        double m = 1;
        in[k] = 0;
        for (int j = 0; j < 5; ++j) if (chal[j] && chal[j] == a->hg) { m = 100; in[k] = 1; }
        w[k] = (a->w > 0 ? a->w : 0.0001) * m;
        if (in[k]) wi += w[k]; else wo += w[k];
    }
    if (g_oddsup) boost_out(w, in, tp->n2, wi, wo);
    for (int k = 0; k < tp->n2; ++k) sum += w[k];
    double x = (double)(rnd() % 1000000u) / 1000000.0 * sum;
    for (int k = 0; k < tp->n2; ++k) { if (x < w[k]) return k; x -= w[k]; }
    return tp->n2 - 1;
}

/* 0.11.0: the 13 chalice profiles of the game's 25 chalices (gameparam: HolygrailEx -> DungeonSubFeatLot -> DungeonFeature -> GemDropModify; doping row = the chalice's id).
 * dop = a GemDropDoping row of the profile (level window + shape multipliers), w = how often the chalice is placed in the drop tables (0 placed counted as 1: ESTIMATE),
 * grp = the effect groups (holygrailTypeGroup), curse = the chalice has dungeon feature 70 / 73 = the +1,000,000 template variant (always a curse). */
typedef struct { int dop, w, grp[5], curse; } Prof;
static const Prof k_prof[13] = {
    {6100, 3, {11}, 0}, {6200, 4, {11, 12}, 0}, {6210, 5, {22}, 0}, {6300, 6, {11, 12, 13}, 0}, {6310, 6, {22, 23}, 0},
    {6401, 2, {11, 12, 13, 14}, 1}, {6420, 5, {34}, 0}, {6500, 5, {11, 12, 13, 14}, 1}, {6502, 2, {11, 12, 13, 14}, 0},
    {6520, 5, {34, 35}, 1}, {6522, 2, {34, 35}, 0}, {6530, 5, {11, 12, 22, 34, 45}, 1}, {6532, 2, {11, 12, 22, 34, 45}, 0}};
static int chal_cnt(int tid) { /* the chosen chalice's chest count of design tid, 0 when it is not in its pool */
    if (g_chal < 0) return 0;
    for (int i = 0; i < k_gpool[g_chal].n; ++i) if (k_gpool[g_chal].e[i].id == tid) return k_gpool[g_chal].e[i].cnt;
    return 0;
}
static void chal_set(int ix) { /* ix: -1 or an index of k_gpool; finds the profile by its doping row */
    g_chal = ix; g_chal_prof = -1;
    if (ix >= 0) for (int p = 0; p < 13; ++p) if (k_prof[p].dop == k_gpool[ix].dop) { g_chal_prof = p; break; }
    if (ix >= 0 && g_chal_prof < 0) g_chal = -1; /* no profile found: fall back to the old rule */
    if (g_fam_sel < 0) api->log("gem_chalice: chalice choice %d (%s), profile %d, pool %d designs", g_chal, g_chal >= 0 ? k_gpool[g_chal].en : "none", g_chal_prof, g_chal >= 0 ? k_gpool[g_chal].n : 0);
}
static int g_pool_kind = 0; /* 0.11.0: 0 normal gem (chalice rules), 1 circle gem (circle-only templates), 2 droplet gem (droplet-only templates) */
static int g_need_slot = -1; /* 0.10.40: with the shape locked, the shape-weight slot (0..3, 5) of the gem's shape: only templates that can make it are used */
static int tpl_find(int id) { for (int t = 0; t < g_ntpl; ++t) if (g_tpl[t].id == id) return t; return -1; }
static int dop_find(int id) { for (int d = 0; d < g_ndop; ++d) if (g_dop[d].id == id) return d; return -1; }
static int tpl_fits(const Tpl* tp, const int lk[3], const int lc[3]) { /* do the locked effects' categories all sit in this template? */
    for (int c = 0; c < 3; ++c) {
        if (!lk[c]) continue;
        int good = 0;
        for (int k = 0; k < tp->n[c]; ++k) if (tp->cand[c][k] == lc[c]) { good = 1; break; }
        if (!good) return 0;
    }
    return 1;
}
/* 0.11.4: the roll's pools. A template's weight in the pool of a gem of kind pk (0 normal, 1 circle, 2 droplet):
 * pk 0: the plain templates (drop-table chance); pk 1 / 2: the circle-only / droplet-only templates (their chance), plus the plain templates that can make that
 * shape (chance x the shape's share of the template's shape weights, e.g. 51510 / 52608 = 100 of 104 circle, 90010 = 100 of 125 droplet). */
static double pool_w(const Tpl* tp, int pk) {
    if (pk == 0 && g_chal >= 0) return (tp->kind == 0 || g_fam_sel >= 0) ? (double)chal_cnt(tp->id) : 0.0; /* 0.3.1: with a family choice the circle-only / droplet-only designs of the pool are ordinary designs of it */ /* gem_chalice: a chosen chalice's own pool and chest counts replace the drop-table chance */
    if (pk == 0) return tp->kind == 0 ? (double)tp->w : 0.0;
    if (tp->kind == pk) return (double)tp->w;
    if (tp->kind != 0) return 0.0;
    const int q = pk == 1 ? 3 : 5;
    if (!(tp->sw[q] > 0)) return 0.0;
    double s = 0;
    for (int j = 0; j < 6; ++j) if (j != 4 && tp->sw[j] > 0) s += tp->sw[j];
    return s > 0 ? (double)tp->w * (double)tp->sw[q] / s : 0.0;
}
static int g_gem_curse = 0; /* 0.11.4: the gem has a curse: its chalice has one, so the result must have one too (and the other way round) */
#define NODOP_LO 15 /* ESTIMATE (no doping row for the circle gems' chalices): level window 15-17 + the template's offset; the wiki's cursed circle gems are 16-19 */
#define NODOP_HI 17
static int tpl_curse_ok(int ti) { return ti >= 0; } /* 0.11.5: the curse is rolled too (the chalice is drawn anew): a gem without a curse can get one and the other way round */
/* 0.11.17: the chalice profiles that can really make a gem of template ti in the gem's level band [plo, phi]. With needq >= 0 (the gem's current shape slot) a profile must give that shape a
 * weight, and esh[] = that shape's share of (template shape weights x the profile's multipliers): how likely the game is to make THAT shape from this template + chalice. */
static int prof_elig(int ti, const int lk[3], const int lc[3], int plo, int phi, int needq, int elig[13], int ewin[13][2], int eti[13], double esh[13]) {
    static const int mkq[6] = {1, 2, 4, 8, 0, 63};
    const int vi0 = tpl_find(g_tpl[ti].id + 1000000);
    int ne = 0;
    for (int p = 0; p < 13; ++p) {
        if (g_chal_prof >= 0 && p != g_chal_prof) continue; /* gem_chalice: only the chosen chalice's profile */
        const int di = dop_find(k_prof[p].dop);
        if (di < 0) continue;
        int rt = ti;
        if (g_chal >= 0 ? (k_gpool[g_chal].chalice == 6409 || g_force_curse) : k_prof[p].curse) { rt = vi0; if (rt < 0) continue; } /* gem_chalice 0.2: with a chalice picked the curse variant is on only for the Cursed and Defiled Chalice (6409: dungeon feature 70 is fixed); the others only get it from a tribute */
        if (!tpl_curse_ok(rt) || !tpl_fits(&g_tpl[rt], lk, lc)) continue;
        const Tpl* tq = &g_tpl[rt];
        const Dop* dp = &g_dop[di];
        if (g_pool_kind == 0) { int bad = 0; for (int c = 0; c < 3; ++c) if (tq->fix[c] > 0 && (tq->fix[c] < plo || tq->fix[c] > phi)) bad = 1; if (bad) continue; } /* 0.11.17: the curse variant too */
        int wmin = dp->mn + tq->off, wmax = dp->mx + tq->off;
        if (wmax > 20) wmax = 20;
        if (wmin > wmax) wmin = wmax;
        if (wmin < 1) wmin = 1;
        const int a = wmin > plo ? wmin : plo, b = wmax < phi ? wmax : phi;
        if (a > b) continue; /* this chalice can not make a gem in the gem's level band */
        double sh = 1;
        if (needq >= 0) {
            const double v = (double)tq->sw[needq] * (double)dp->mul[needq];
            if (!(v > 0)) continue; /* this chalice gives the shape no weight */
            double sum = 0;
            for (int q = 0; q < 6; ++q) if (mkq[q]) { const double x = (double)tq->sw[q] * (double)dp->mul[q]; if (x > 0) sum += x; }
            sh = sum > 0 ? v / sum : 0;
        }
        elig[ne] = p; ewin[ne][0] = a; ewin[ne][1] = b; eti[ne] = rt; esh[ne] = sh; ++ne;
    }
    return ne;
}
static int natural_roll_one(const int lk[3], const int old[3], int T, int fx0, int out[4]) {
    int lc[3] = {-1, -1, -1}, ok[NTPL], nok = 0;
    int plo = 0, phi = 20;
    const int pk = g_pool_kind;
    const int needq = pk == 0 ? g_need_slot : pk == 2 ? 5 : -1;
    level_band(T, &plo, &phi);
    for (int c = 0; c < 3; ++c)
        if (lk[c] && (lc[c] = id_to_cat(old[c], c)) < 0) return 0;
    for (int t = 0; t < g_ntpl; ++t) {
        const Tpl* tp = &g_tpl[t];
        if (tp->id >= 1000000 || pool_w(tp, pk) <= 0) continue; /* the base rows; the curse variant is found by id */
        const int vi = tpl_find(tp->id + 1000000);
        int good = tpl_fits(tp, lk, lc);
        if (!good && vi >= 0) good = tpl_fits(&g_tpl[vi], lk, lc);
        if (good && needq >= 0 && !(tp->sw[needq] > 0)) good = 0; /* the locked shape must be one this template can make */
        if (good && pk != 0 && tp->kind == pk && tp->fix[0] > 0 && (tp->fix[0] < plo || tp->fix[0] > phi)) good = 0;
        if (good && pk == 0) for (int c = 0; c < 3; ++c) if (tp->fix[c] > 0 && (tp->fix[c] < plo || tp->fix[c] > phi)) good = 0; /* 0.11.17: a row that names its effect with a fixed level (e.g. 124000 = level 1) is only used when that level is inside the gem's own band: a roll never drops a gem into another band */ /* a circle / droplet row has its level fixed: it must lie in the gem's band */
        if (good) ok[nok++] = t;
    }
    if (!nok) return 0;
    /* 0.11.17: SHAPE FIRST. A gem of a given shape (radial / triangle / chipped) can only come from templates + chalices that give that shape a weight, and a template's chance is its
     * drop chance x how likely the game is to make THIS shape from it (so a radial gem mostly comes from radial-heavy chalices). The shape change (OOS) and the effect change (OOE) then
     * happen inside that pool, at the game's own odds. */
    const int wsh = (pk == 0 && needq >= 0 && g_ndop > 0);
    double tws[NTPL];
    if (wsh) {
        int n2 = 0;
        for (int j = 0; j < nok; ++j) {
            int el[13], ew[13][2], et[13];
            double es[13], s = 0;
            const int ne = prof_elig(ok[j], lk, lc, plo, phi, needq, el, ew, et, es);
            for (int i = 0; i < ne; ++i) s += es[i];
            const double w = pool_w(&g_tpl[ok[j]], pk) * s / 13.0;
            if (w > 0) { ok[n2] = ok[j]; tws[n2] = w; ++n2; }
        }
        nok = n2;
        if (!nok) return 0;
    }
    for (int tries = 0; tries < 200; ++tries) {
        int ti = ok[0];
        { /* weighted pick among the templates that fit the locks (the drop-table chance) */
            double sw = 0;
            for (int j = 0; j < nok; ++j) sw += wsh ? tws[j] : pool_w(&g_tpl[ok[j]], pk);
            double x = (double)(rnd() % 1000000u) / 1000000.0 * sw;
            for (int j = 0; j < nok; ++j) { ti = ok[j]; const double wj = wsh ? tws[j] : pool_w(&g_tpl[ok[j]], pk); if (x < wj) break; x -= wj; }
        }
        int chal[5] = {0, 0, 0, 0, 0};
        g_dop_pick = -1;
        g_win = 0;
        const int vi0 = tpl_find(g_tpl[ti].id + 1000000);
        if (pk != 0 && g_tpl[ti].kind == pk) { /* a circle-only / droplet-only row: fixed level, no chalice */
            if (!tpl_fits(&g_tpl[ti], lk, lc)) continue;
        } else if (pk == 1) { /* a plain template as a circle gem (no doping row exists for it: window ESTIMATED) */
            int opt[2], no = 0; /* the plain row (a chalice without a curse) or its +1,000,000 row (a cursed chalice), as the locks allow */
            if (tpl_fits(&g_tpl[ti], lk, lc)) opt[no++] = ti;
            if (vi0 >= 0 && tpl_fits(&g_tpl[vi0], lk, lc)) opt[no++] = vi0;
            if (!no) continue;
            ti = opt[(int)(rnd() % (unsigned)no)];
            g_wmin = NODOP_LO + g_tpl[ti].off; g_wmax = NODOP_HI + g_tpl[ti].off;
            if (g_wmax > 20) g_wmax = 20;
            if (g_wmin > g_wmax) g_wmin = g_wmax;
            { const int a = g_wmin > plo ? g_wmin : plo, b = g_wmax < phi ? g_wmax : phi; if (a > b) continue; g_wmin = a; g_wmax = b; }
            g_win = 1;
        } else if (g_ndop > 0) { /* pk 0, or a plain template as a droplet gem: ONE chalice profile that can really make this gem, all equally likely (0.11.4: no placement weights) */
            int elig[13], ewin[13][2], eti[13];
            double esh[13];
            const int ne = prof_elig(ti, lk, lc, plo, phi, needq, elig, ewin, eti, esh);
            if (!ne) continue;
            int e = (int)(rnd() % (unsigned)ne);
            if (wsh) { /* the chalice is weighed by how likely it makes the gem's shape */
                double sum = 0;
                for (int i = 0; i < ne; ++i) sum += esh[i];
                double x = (double)(rnd() % 1000000u) / 1000000.0 * sum;
                for (int i = 0; i < ne; ++i) { e = i; if (x < esh[i]) break; x -= esh[i]; }
                api->log("gem_chalice: SHAPE pool: shape slot %d, template %d, chalice %d (share of this shape %.4f), %d chalices can make it", needq, g_tpl[eti[e]].id, k_prof[elig[e]].dop, esh[e], ne);
            }
            const int pi = elig[e];
            for (int j = 0; j < 5; ++j) chal[j] = k_prof[pi].grp[j];
            ti = eti[e];
            g_wmin = ewin[e][0]; g_wmax = ewin[e][1];
            g_win = 1; g_dop_pick = dop_find(k_prof[pi].dop);
        } else continue;
        const Tpl* tp = &g_tpl[ti];
        g_tpl_pick = ti;
        int32_t cur[6] = {-1, -1, -1, -1, -1, -1};
        int o[4] = {-1, -1, -1, -1}, Tl = T, good = 1, ooe_n[4][3] = {{0}}, oflag[4] = {0, 0, 0, 0}; /* 0.11.12: effects rolled in this attempt, and how many came from outside the chalice's groups (OOE) */
        for (int c = 0; c < 3; ++c) if (lk[c]) cur[c] = old[c]; /* the locked families are in the picture first */
        for (int c = 0; c < 4 && good; ++c) { /* c 3 = the second "other" slot (0.11.1), rolled after the curse so the curse keeps its place in the order of the effects */
            int id = -1;
            if (c == 3 ? (!SECOND_OTHER || tp->n2 == 0) : (tp->n[c] == 0 && !tp->fxid[c])) continue; /* this template has no such slot (e.g. no other effect, no curse): the gem has none */
            const int fx = c == 0 ? fx0 : c == 3 ? 0 : (g_lock_level && old[c] >= 0);
            const int lvfix = tp->fix[c == 3 ? 1 : c];
            if (c < 3 && lk[c]) {
                id = relevel_id(old[c], lvfix ? lvfix : fx ? old[c] % 100 : roll_level(Tl));
                if (c == 0 && fx0 && !lvfix) id = relevel_id(old[0], T);
            } else {
                int cix = -1;
                if (c < 3 && tp->fxid[c]) id = tp->fxid[c]; /* 0.3: a fixed-effect slot */
                else for (int a = 0; a < 24 && id < 0; ++a) {
                    const int ci = c == 3 ? tp->cand2[pick_cand2_w(tp, chal)] : tp->cand[c][pick_cand_w(tp, c, chal)];
                    const int L = lvfix ? lvfix : fx ? (c == 0 ? T : old[c] % 100) : roll_level(Tl);
                    const int cand = cat_to_id(ci, L);
                    if (cand < 0) continue;
                    int clash = 0;
                    for (int j = 0; j < 6 && !clash; ++j)
                        if (cur[j] >= 0 && cur[j] < 1000000 && g_cat[ci].excl > 0 && excl_of_kind(cur[j] / 100) == g_cat[ci].excl) clash = 1;
                    if (clash || fam_dup(cand, cur, -1)) continue;
                    id = cand; cix = ci;
                }
                if (id >= 0 && cix >= 0) { int ing = 0, any = 0; for (int j = 0; j < 5; ++j) if (chal[j]) { any = 1; if (chal[j] == g_cat[cix].hg) ing = 1; } if (any) { ++ooe_n[c][ing ? 0 : g_cat[cix].hg == 0 ? 1 : 2]; if (!ing && g_cat[cix].hg != 0 && c < 2) oflag[c] = 1; } } /* 0.11.16: in / none (hg 0) / out (another chalice's group = the real OOE), per slot */
            }
            if (id < 0) { good = 0; break; }
            o[c] = id;
            cur[c == 3 ? 3 : c] = id;
            if (c == 0) Tl = id % 100;
        }
        if (good) { api->log("gem_chalice: OOE in/none/out main %d %d %d | other %d %d %d | curse %d %d %d (groups %d %d %d %d %d, odds_up %d)", ooe_n[0][0], ooe_n[0][1], ooe_n[0][2], ooe_n[1][0], ooe_n[1][1], ooe_n[1][2], ooe_n[2][0], ooe_n[2][1], ooe_n[2][2], chal[0], chal[1], chal[2], chal[3], chal[4], g_oddsup); out[0] = o[0]; out[1] = o[1]; out[2] = o[2]; out[3] = o[3]; for (int c = 0; c < 4; ++c) g_ooe_flag[c] = oflag[c]; g_win = 0; return 1; }
    }
    g_win = 0;
    return 0;
}

/* 0.3: a family choice rolls inside ONE member chalice of the family, tried in random order until one makes a gem (the curse variant first family_curse_pct(T) percent of the time, the other kind as the fallback). */
static int natural_roll(const int lk[3], const int old[3], int T, int fx0, int out[4]) {
    if (g_fam_sel < 0) { g_force_curse = 0; return natural_roll_one(lk, old, T, fx0, out); }
    int mem[K_GPOOL_N], nm = 0;
    for (int i = 0; i < K_GPOOL_N; ++i) if (k_gpool[i].family == g_fam_sel + 1) mem[nm++] = i;
    for (int i = nm - 1; i > 0; --i) { const int j = (int)(rnd() % (unsigned)(i + 1)); const int t = mem[i]; mem[i] = mem[j]; mem[j] = t; }
    for (int i = 0; i < nm; ++i) {
        chal_set(mem[i]);
        if (g_chal < 0) continue;
        const int cf = (int)(rnd() % 100u) < family_curse_pct(T);
        for (int a = 0; a < 2; ++a) {
            g_force_curse = a == 0 ? cf : !cf;
            if (natural_roll_one(lk, old, T, fx0, out)) {
                api->log("gem_chalice: family %d rolled in chalice %d (curse variant %d)", g_fam_sel, k_gpool[g_chal].chalice, g_force_curse);
                return 1;
            }
        }
    }
    g_force_curse = 0;
    return 0;
}

/* 0.10.14: the REALISTIC range of effect k of the gem whose effects are ef[]: only the rating bands that some natural template (see build_tpl) allows for that
 * slot together with the OTHER two effects' categories on the gem. A template fixes each slot's band, so e.g. a gem with a band-5 main effect can only have a
 * band-1 other effect (template shares in the 1.09 tables: main 5 -> other 1 only), and then there is no range to show. Returns 1 when the gem fits at least one
 * template (out may then be empty = one band only), 0 when it fits none (a gem the game would not make) so the caller shows the wide range instead. */
static int effect_range_real(const int32_t* ef, int k, char* out, size_t cap) {
    out[0] = 0;
    if (ef[k] < 0 || ef[k] >= 1000000) return 0;
    build_pool();
    build_tpl();
    if (g_ntpl <= 0) return 0;
    int cc[3] = {-1, -1, -1};
    for (int j = 0; j < 6; ++j) {
        if (ef[j] < 0 || ef[j] >= 1000000) continue;
        const int c = effect_class(ef[j]);
        if (c < 0 || c > 2 || cc[c] >= 0) continue;
        cc[c] = id_to_cat(ef[j], c);
    }
    const int c0 = effect_class(ef[k]);
    if (c0 < 0 || c0 > 2 || cc[c0] < 0) return 0;
    const int f0 = g_cat[cc[c0]].f;
    unsigned mask = 0;
    int fits = 0, nmatch = 0;
    for (int t = 0; t < g_ntpl; ++t) {
        int good = g_tpl[t].kind == 0;
        for (int c = 0; c < 3 && good; ++c) {
            if (c == c0 || cc[c] < 0) continue;
            good = 0;
            for (int x = 0; x < g_tpl[t].n[c]; ++x) if (g_tpl[t].cand[c][x] == cc[c]) { good = 1; break; }
        }
        if (!good) continue;
        ++nmatch;
        for (int x = 0; x < g_tpl[t].n[c0]; ++x) {
            const Cat* a = &g_cat[g_tpl[t].cand[c0][x]];
            if (a->c == c0 && a->f == f0) { mask |= 1u << a->band; fits = 1; }
        }
    }
    if (!fits) {
        api->log("gem_chalice: RANGE effect %d (slot %d, class %d, band %d) cats %d %d %d: no template fits (%d matched without this slot) -> wide range", (int)ef[k], k, c0, g_cat[cc[c0]].band, cc[0], cc[1], cc[2], nmatch);
        return 0;
    }
    range_bands(c0, f0, ef[k] % 100, mask, out, cap);
    api->log("gem_chalice: RANGE effect %d (slot %d, class %d, band %d) cats %d %d %d: %d templates fit, bands mask 0x%02x -> '%s'", (int)ef[k], k, c0, g_cat[cc[c0]].band, cc[0], cc[1], cc[2], nmatch, mask, out[0] ? out : "(one band, no range)");
    return 1;
}

/* 0.11.12: g_cost_on is a switch again (checkbox cost_on), declared near g_oddsup */
/* 0.10.28 ROLL COST (the user's table). The tier is the gem's CURRENT level (its main effect's level, before the roll): 1-7: 1000 echoes + 3 Blood Stone Shards (goods 3000);
 * 8-14: 20000 echoes + 5 Twin Blood Stone Shards (3010); 15-19: 20000 echoes + 1 Blood Stone Chunk (3020) + 5 insight; 20: 200000 echoes + 1 Blood Rock (3030) + 10 insight.
 * Materials: the amount is the 3rd u32 of the item's 16-byte inventory entry (0.10.25-0.10.27 tests: lowered by put32, the inventory screen and a save agreed).
 * Echoes / insight: player_stat_set ("write from on_frame" in the API), so the amounts are queued and taken in on_frame. Checked before the roll, taken after a roll that worked.
 * MAT_MIN_LEFT 0: a material may go down to 0 (UNTESTED: whether an entry with amount 0 is harmless; set 1 to always keep one). */
#define MAT_MIN_LEFT 0
typedef struct { int echoes, goods, goods_n, insight; const char* gname; const char* gname_ko; } Cost;
static Cost cost_for(int lv) {
    if (lv >= 18) return (Cost){20000, 3020, 1, 2, "Blood Stone Chunk", "혈석의 덩어리"}; /* 0.11.19: the user's tiers by level band */
    if (lv >= 15) return (Cost){10000, 3010, 5, 1, "Twin Blood Stone Shards", "혈석의 쌍둥이 파편"};
    if (lv >= 13) return (Cost){1000, 3000, 3, 0, "Blood Stone Shard", "혈석의 파편"};
    return (Cost){1000, 0, 0, 0, "", ""}; /* level 12 and below: blood echoes only, no materials (goods_n 0) */
}
static int g_pend_echo, g_pend_insight; /* taken from the player in on_frame */
static int mat_find(int goods, uint64_t* qa, uint32_t* qty) { /* the amount's address in the inventory entry of that goods id */
    const uint64_t inv = inventory();
    if (!inv) return 0;
    const uint32_t cnt = rd32(inv + 0x34c), last = rd32(inv + 0x3b0);
    const uint64_t lists[2] = {rd64(inv + 0x380), rd64(inv + 0x370)};
    for (int w = 0; w < 2; ++w) {
        const uint64_t list = lists[w];
        const int32_t cn = w ? (int32_t)(last + 1 - cnt) : (int32_t)cnt;
        if (!list || cn <= 0 || cn > 0x2000) continue;
        for (int32_t i = 0; i < cn; ++i) {
            uint32_t e[4];
            if (rd(list + 16u * (uint32_t)i, e, 16) != 0) break;
            if ((e[1] & 0x0fffffffu) == (uint32_t)goods && (e[1] >> 28) == 4) { *qa = list + 16u * (uint32_t)i + 8u; *qty = e[2]; return 1; }
        }
    }
    return 0;
}
/* 1 when the player can pay; otherwise 0 and a short reason in why */
static int can_pay(const Cost* c, char* why, size_t n) {
    int64_t v = 0;
    if (!g_cost_on) return 1;
    if (api->player_stat_get("echoes", &v) != 0) { snprintf(why, n, "%s", T("Cannot read your blood echoes", "피의 유지를 읽을 수 없습니다")); return 0; }
    if (v - g_pend_echo < c->echoes) { snprintf(why, n, T("Need %d blood echoes", "피의 유지 %d 필요"), c->echoes); return 0; }
    if (c->insight > 0) {
        if (api->player_stat_get("insight", &v) != 0) { snprintf(why, n, "%s", T("Cannot read your insight", "계몽을 읽을 수 없습니다")); return 0; }
        if (v - g_pend_insight < c->insight) { snprintf(why, n, T("Need %d insight", "계몽 %d 필요"), c->insight); return 0; }
    }
    uint64_t qa = 0;
    uint32_t q = 0;
    if (c->goods_n > 0 && (!mat_find(c->goods, &qa, &q) || (int)q < c->goods_n + MAT_MIN_LEFT)) { snprintf(why, n, T("Need %d x %s", "%d개 필요: %s"), c->goods_n, g_ko ? c->gname_ko : c->gname); return 0; }
    return 1;
}
static void pay(const Cost* c) {
    if (!g_cost_on) { api->log("gem_chalice: COST off, nothing taken"); return; }
    uint64_t qa = 0;
    uint32_t q = 0;
    if (c->goods_n > 0 && mat_find(c->goods, &qa, &q) && (int)q >= c->goods_n) put32(qa, (int32_t)(q - (uint32_t)c->goods_n));
    g_pend_echo += c->echoes;
    g_pend_insight += c->insight;
    api->log("gem_chalice: COST echoes %d, %d x goods %d (%u -> %u), insight %d", c->echoes, c->goods_n, c->goods, (unsigned)q, (unsigned)(q - (uint32_t)c->goods_n), c->insight);
}
static void fill_chalice_page(void) { /* 0.3.4: the first page in the game's language; again when the language changes */
    static int done = -1;
    static BbOption r[FAM_N];
    static const char* const key[FAM_N] = {"c0", "c1", "c2", "c3"};
    apply_language();
    if (done == (g_ko ? 1 : 0)) return;
    for (int i = 0; i < FAM_N; ++i) r[i] = (BbOption){BB_OPT_ACTION | BB_OPT_OPEN | BB_OPT_LIVE, key[i], g_ko ? k_fam_ko[i] : k_fam_en[i], T("Roll with this chalice.", "이 성배로 굴립니다."), k_list_page[i], 0, 0, 0};
    if (api->panel_rows("gem_chalice", "gems", r, FAM_N) == 0) done = g_ko ? 1 : 0;
}
static void frame_cb(void* user) { /* the hotkey, and the stat writes of a paid roll, on the main thread */
    (void)user;
    fill_chalice_page();
#ifdef GEM_DEBUG_HOTKEY /* 0.11.21: the hotkey exists only in a debug build (gcc -DGEM_DEBUG_HOTKEY); a release build has no way to switch the cost off */
    { /* 0.11.14: Shift+Alt+F11 switches the roll cost on / off (scancode 68 = F11, 225 / 229 = left / right Shift, 226 / 230 = left / right Alt) */
        static int was = 0;
        BbInput in;
        if (api->input_as && api->input_as("gem_chalice", &in) == 0) {
            const int now = in.key[68] && (in.key[225] || in.key[229]) && (in.key[226] || in.key[230]);
            if (now && !was) {
                g_cost_on = !g_cost_on;
                api->log("gem_chalice: Shift+Alt+F11, cost_on = %d", g_cost_on);
                api->show_message(g_cost_on ? "Roll cost: ON" : "Roll cost: OFF (free rolls)", 2.0f);
            }
            was = now;
        }
    }
#endif
    if (g_pend_echo <= 0 && g_pend_insight <= 0) return;
    int64_t v = 0;
    if (g_pend_echo > 0 && api->player_stat_get("echoes", &v) == 0) {
        const int64_t nv = v > g_pend_echo ? v - g_pend_echo : 0;
        api->log("gem_chalice: COST echoes %lld -> %lld (set rc %d)", (long long)v, (long long)nv, api->player_stat_set("echoes", nv));
        g_pend_echo = 0;
    }
    if (g_pend_insight > 0 && api->player_stat_get("insight", &v) == 0) {
        const int64_t nv = v > g_pend_insight ? v - g_pend_insight : 0;
        api->log("gem_chalice: COST insight %lld -> %lld (set rc %d)", (long long)v, (long long)nv, api->player_stat_set("insight", nv));
        g_pend_insight = 0;
    }
}

/* 0.10.29: the text of the "Roll the dice?" confirm dialog: the level band and the cost, one bullet per line */
static void fmt_num(char* out, size_t n, long long v) { /* 49434 -> "49,434" */
    char t[32];
    snprintf(t, sizeof t, "%lld", v < 0 ? -v : v);
    const size_t l = strlen(t);
    size_t o = 0;
    if (v < 0 && o + 1 < n) out[o++] = '-';
    for (size_t k = 0; k < l && o + 2 < n; ++k) {
        out[o++] = t[k];
        const size_t left = l - k - 1;
        if (left > 0 && left % 3 == 0) out[o++] = ',';
    }
    out[o] = 0;
}
/* the numbers of the next roll for this gem (its effects ef): the level band and what it costs, with the player's amounts as they will stand after it */
typedef struct { int lo, hi, special; Cost cs; long long echo_have, ins_have; int ins_ok, echo_ok, mat_have, mat_ok; } RollInfo;
static void roll_info(const int32_t* ef, RollInfo* ri) {
    int old[3] = {-1, -1, -1};
    memset(ri, 0, sizeof *ri);
    for (int k = 0; k < 6; ++k) {
        if (ef[k] < 0) continue;
        if (ef[k] >= 1000000) { ri->special = 1; continue; }
        const int c = effect_class(ef[k]);
        if (c >= 0 && c < 3 && old[c] < 0) old[c] = ef[k];
    }
    int lv = old[0] >= 0 ? old[0] % 100 : 0;
    for (int c = 1; c < 3 && lv == 0; ++c) if (old[c] >= 0) lv = old[c] % 100;
    if (lv == 0) ri->special = 1;
    else level_band(lv, &ri->lo, &ri->hi);
    ri->cs = cost_for(lv ? lv : 1);
    int64_t v = 0;
    if (api->player_stat_get("echoes", &v) == 0) { ri->echo_ok = 1; ri->echo_have = (long long)v - g_pend_echo; }
    if (ri->cs.insight > 0 && api->player_stat_get("insight", &v) == 0) { ri->ins_ok = 1; ri->ins_have = (long long)v - g_pend_insight; }
    uint64_t qa = 0;
    uint32_t q = 0;
    if (mat_find(ri->cs.goods, &qa, &q)) { ri->mat_ok = 1; ri->mat_have = (int)q; }
}
/* the roll row's help = the text of the yes / no dialog. The host keeps only the first sentence of a help: ONE short sentence, no line breaks */
static const char* roll_help(const int32_t* ef) {
    static char buf[200];
    RollInfo ri;
    apply_language();
    if (!g_cost_on) return T("Cost: off (free rolls).", "소모: 꺼짐 (무료).");
    roll_info(ef, &ri);
    char a[24];
    fmt_num(a, sizeof a, ri.cs.echoes);
    const char* const gn = g_ko ? ri.cs.gname_ko : ri.cs.gname;
    size_t n = 0;
    if (g_ko) n += (size_t)snprintf(buf + n, sizeof buf - n, "소모: 피의 유지 %s", a);
    else n += (size_t)snprintf(buf + n, sizeof buf - n, "Cost: %s echoes", a);
    if (ri.cs.goods_n > 0) {
        if (g_ko) n += (size_t)snprintf(buf + n, sizeof buf - n, " / %s %d", gn, ri.cs.goods_n);
        else n += (size_t)snprintf(buf + n, sizeof buf - n, " / %d %s", ri.cs.goods_n, gn);
    }
    if (ri.cs.insight > 0) n += (size_t)snprintf(buf + n, sizeof buf - n, g_ko ? " / 계몽 %d" : " / %d insight", ri.cs.insight);
    const int short_echo = ri.echo_ok && ri.echo_have < ri.cs.echoes;
    const int short_mat = ri.cs.goods_n > 0 && (!ri.mat_ok || ri.mat_have < ri.cs.goods_n + MAT_MIN_LEFT);
    const int short_ins = ri.cs.insight > 0 && ri.ins_ok && ri.ins_have < ri.cs.insight;
    if (short_echo || short_mat || short_ins) n += (size_t)snprintf(buf + n, sizeof buf - n, "%s", T(" [NOT ENOUGH]", " [부족]"));
    snprintf(buf + n, sizeof buf - n, "%s", ".");
    return buf;
}
static int roll_band(const int32_t* ef, int* lo, int* hi) { /* 1 and the band of the gem's level, 0 for a gem without a level (rune effects) */
    RollInfo ri;
    roll_info(ef, &ri);
    if (ri.special) return 0;
    *lo = ri.lo; *hi = ri.hi;
    return 1;
}
/* 0.10.32: ONE row under the button: label "소비재화" / "Cost", the value the short amounts that fit, the help line all of it (one sentence; the host cuts about 68 characters) */
static void roll_rows(const int32_t* ef, BbOption* r, size_t* np) {
    static char val[64], help[200];
    RollInfo ri;
    apply_language();
    if (!g_cost_on) { r[(*np)++] = (BbOption){BB_OPT_INFO, "c_cost", T("Cost", "소비재화"), T("Cost is off (Shift+Alt+F11).", "소비재화가 꺼져 있습니다 (Shift+Alt+F11)."), T("off", "꺼짐"), 0, 0, 0}; return; }
    roll_info(ef, &ri);
    const char* gs = "";
    switch (ri.cs.goods) {
    case 3000: gs = T("Shard", "파편"); break;
    case 3010: gs = T("Twin Shards", "쌍둥이 파편"); break;
    case 3020: gs = T("Chunk", "덩어리"); break;
    default: gs = T("Rock", "핏바위"); break;
    }
    const char* const gn = g_ko ? ri.cs.gname_ko : ri.cs.gname;
    const int short_echo = ri.echo_ok && ri.echo_have < ri.cs.echoes;
    const int short_mat = ri.cs.goods_n > 0 && (!ri.mat_ok || ri.mat_have < ri.cs.goods_n + MAT_MIN_LEFT);
    const int short_ins = ri.cs.insight > 0 && ri.ins_ok && ri.ins_have < ri.cs.insight;
    const char* const lack = (short_echo || short_mat || short_ins) ? T("[NOT ENOUGH] ", "[부족] ") : "";
    char a[24], b[24], c2[24];
    fmt_num(a, sizeof a, ri.cs.echoes);
    /* the value: only what fits */
    size_t n = (size_t)snprintf(val, sizeof val, "%s%s", lack, a);
    if (ri.cs.goods_n > 0) n += (size_t)snprintf(val + n, sizeof val - n, " / %s %d", gs, ri.cs.goods_n);
    if (ri.cs.insight > 0) snprintf(val + n, sizeof val - n, g_ko ? " / 계몽 %d" : " / Insight %d", ri.cs.insight);
    /* the help: every amount with before -> after, one sentence */
    n = (size_t)snprintf(help, sizeof help, "%s", lack);
    if (ri.echo_ok) {
        fmt_num(b, sizeof b, ri.echo_have); fmt_num(c2, sizeof c2, ri.echo_have - ri.cs.echoes);
        n += (size_t)snprintf(help + n, sizeof help - n, "%s %s (%s->%s)", T("Echoes", "피의 유지"), a, b, c2);
    } else n += (size_t)snprintf(help + n, sizeof help - n, "%s %s", T("Echoes", "피의 유지"), a);
    if (ri.cs.goods_n > 0) {
        if (ri.mat_ok) n += (size_t)snprintf(help + n, sizeof help - n, ", %s %d (%d->%d)", gn, ri.cs.goods_n, ri.mat_have, ri.mat_have - ri.cs.goods_n);
        else n += (size_t)snprintf(help + n, sizeof help - n, ", %s %d (0)", gn, ri.cs.goods_n);
    }
    if (ri.cs.insight > 0) {
        if (ri.ins_ok) n += (size_t)snprintf(help + n, sizeof help - n, ", %s %d (%lld->%lld)", T("Insight", "계몽"), ri.cs.insight, ri.ins_have, ri.ins_have - ri.cs.insight);
        else n += (size_t)snprintf(help + n, sizeof help - n, ", %s %d", T("Insight", "계몽"), ri.cs.insight);
    }
    r[(*np)++] = (BbOption){BB_OPT_INFO, "c_cost", T("Cost", "소비재화"), help, val, 0, 0, 0};
}

static void roll_gem(void) {
    static const int32_t shapes[5] = {1, 2, 4, 8, 63};
    const uint64_t oa = sel_obj();
    if (!oa) {
        api->log("gem_chalice: roll refused: the gem is gone or the list is stale (handle 0x%08x)", (unsigned)g_sel);
        msg_t("Gem not found: refresh the list", "혈석을 찾을 수 없음: 목록을 새로고침하세요", 3.0f);
        return;
    }
    if (g_fam_sel < 0) { /* 0.3.2: no chalice type picked = no roll */
        api->log("gem_chalice: roll refused: no chalice type picked");
        msg_t("Pick a chalice on the previous screen", "이전 화면에서 성배를 고르세요", 3.0f);
        return;
    }
    build_pool();
    if (!g_fn[0] || !g_fn[1] || !g_fn[2]) {
        api->log("gem_chalice: roll refused: the effect tables are not loaded (main %d other %d curse %d)", g_fn[0], g_fn[1], g_fn[2]);
        msg_t("Effect tables not loaded: load a character", "효과표가 로드되지 않음: 캐릭터를 불러오세요", 3.0f);
        return;
    }
    g_rng ^= (uint64_t)time(0) * 0x9E3779B97F4A7C15ull + (++g_rolls) * 0xD1B54A32D192ED03ull;
    if (!g_rng) g_rng = 88172645463325252ull;
    int32_t m0 = 0, m1, e0[6], e1[6];
    rd(oa + 0x1c, &m0, 4);
    for (int k = 0; k < 6; ++k) {
        e0[k] = -1;
        rd(oa + 0x20 + 4u * (unsigned)k, &e0[k], 4);
        e1[k] = e0[k];
    }
    m1 = m0;
    int32_t pm = m0; /* 0.11.18: the pool shape: the base shape of this gem when its last roll was ours and nothing changed the shape since */
    if (!g_lock_shape && g_base_mask && g_base_h == g_sel && g_base_oa == oa && g_last_mask == m0) pm = g_base_mask;
    if (pm != m0) api->log("gem_chalice: BASE shape %d kept (gem shows %d after a shape change)", (int)pm, (int)m0);
    /* the shape: after the natural roll (it needs the template and the doping row); the plain random shape only when there are no templates */
    int special = 0, old[3] = {-1, -1, -1};
    for (int k = 0; k < 6; ++k) {
        if (e0[k] < 0) continue;
        if (e0[k] >= 1000000) special = 1; /* a rune effect on a gem: its effects are left alone, only the shape rolls */
        else if (old[effect_class(e0[k])] < 0) old[effect_class(e0[k])] = e0[k]; /* the first effect of each class */
    }
    if (special) { /* 0.3.2: a gem with a rune effect is refused, nothing is paid */
        api->log("gem_chalice: roll refused: special gem (rune effect)");
        msg_t("This special gem cannot be rolled", "특수 혈석은 굴릴 수 없습니다", 3.0f);
        return;
    }
    Cost cost;
    { /* the cost of this roll by the gem's current level (a rune gem, with no level, pays the lowest tier) */
        int lv = old[0] >= 0 ? old[0] % 100 : 0;
        for (int c = 1; c < 3 && lv == 0; ++c) if (old[c] >= 0) lv = old[c] % 100;
        cost = cost_for(lv ? lv : 1);
        char why[64];
        if (!can_pay(&cost, why, sizeof why)) {
            api->log("gem_chalice: roll refused: %s (level %d)", why, lv);
            api->show_message(why, 3.5f);
            return;
        }
    }
    int rf[4] = {0, 0, 0, 0}, ro[4] = {-1, -1, -1, -1}; /* 0.3.9: which rolled slots were OOE, and the effect ids rolled */
    g_roll_oos = 0;
    g_mk_h = 0; /* the old marks go with the old roll */
    const char* curse_note = "special gem, untouched";
    if (!special) {
        int out[4] = {-1, -1, -1, -1}, lk[3];
        for (int c = 0; c < 3; ++c) lk[c] = g_lock[c] && old[c] >= 0;
        /* A lock keeps the effect (its family) and lets its LEVEL follow the gem: the gem's level T is the main effect's new level (old +-3), the others
         * are placed around T (+-3). The locked effects are in the picture before anything is rolled, so a rolled effect never repeats a locked family. */
        int T = old[0] >= 0 ? old[0] % 100 : rnd_range(1, 20);
        int natural_done = 0;
        g_dop_pick = -1;
        build_tpl();
        build_dop();
        if (g_ntpl > 0) {
            int nat[4];
            g_need_slot = -1;
            g_pool_kind = g_fam_sel >= 0 ? 0 : pm == 8 ? 1 : pm == 63 ? 2 : 0; /* 0.3.1: a family choice rolls EVERY gem (circle / droplet too) in the family's pool; the gem's old shape does not matter unless the shape is locked */ /* 0.11.0: a circle gem is rolled only among circle-only templates, a droplet gem among droplet-only ones */
            if (g_pool_kind == 0 && !(g_fam_sel >= 0 && !g_lock_shape)) { static const int32_t mkk[6] = {1, 2, 4, 8, 0, 63}; for (int q = 0; q < 6; ++q) if (mkk[q] && mkk[q] == pm) g_need_slot = q; }
            g_gem_curse = old[2] >= 0;
            int nr_ok = natural_roll(lk, old, T, g_lock_level && old[0] >= 0, nat);
            if (!nr_ok && g_need_slot >= 0 && !g_lock_shape) { g_need_slot = -1; api->log("gem_chalice: no template fits this shape, rolled without the shape pool"); nr_ok = natural_roll(lk, old, T, g_lock_level && old[0] >= 0, nat); }
            g_need_slot = -1;
            if (!nr_ok) {
                api->log("gem_chalice: roll refused: no natural gem has the locked effects (locks main %d other %d curse %d, level lock %d)", g_lock[0], g_lock[1], g_lock[2], g_lock_level);
                msg_t(g_pool_kind ? "No circle / droplet gem of the game fits this level range or these locks" : g_lock_shape ? "No natural gem has these locks with this shape: unlock one" : (g_fam_sel >= 0 && !lk[0] && !lk[1] && !lk[2]) ? "This chalice has no gem for this gem's level: pick another chalice" : "No natural gem has these locked effects: unlock one", g_pool_kind ? "이 레벨 구간이나 잠금에 맞는 원형 / 물방울 혈석이 게임에 없습니다" : g_lock_shape ? "이 모양과 잠금에 맞는 혈석이 게임에 없습니다: 잠금 하나를 푸세요" : "잠근 효과에 맞는 혈석이 게임에 없습니다: 잠금 하나를 푸세요", 3.0f);
                return;
            }
            for (int c = 0; c < 4; ++c) { out[c] = nat[c]; rf[c] = g_ooe_flag[c]; ro[c] = nat[c]; }
            natural_done = 1;
            if (!g_lock_shape && g_pool_kind == 0 && g_dop_pick >= 0 && g_dop_pick < g_ndop) { /* GemGen shape weights x the doping row's shape multipliers (OOS ~3%) */
                static const int32_t mk[6] = {1, 2, 4, 8, 0, 63};
                double w[6], sum = 0;
                int top = 0;
                for (int q = 0; q < 6; ++q) {
                    w[q] = mk[q] ? (double)g_tpl[g_tpl_pick].sw[q] * (double)g_dop[g_dop_pick].mul[q] : 0;
                    if (w[q] < 0) w[q] = 0;
                }
                for (int q = 1; q < 6; ++q) if (w[q] > w[top]) top = q; /* 0.3.9: the main shape of this design + chalice, before any boost */
                if (g_shapeup) boost_shape(w); /* 0.3.7 */
                for (int q = 0; q < 6; ++q) sum += w[q];
                if (g_tpl[g_tpl_pick].kind == 1) m1 = 8; /* 0.3.1: a circle-only / droplet-only design makes that shape (the doping row's 0 would leave the old shape) */
                else if (g_tpl[g_tpl_pick].kind == 2) m1 = 63;
                else if (sum > 0) {
                    int oq = 0;
                    const int pq = shape_draw(w, top, &oq);
                    if (pq >= 0) m1 = mk[pq];
                    g_roll_oos = oq;
                }
                api->log("gem_chalice: ROLL window %d-%d (doping row %d, offset %d), shape weights %g %g %g %g %g", g_wmin, g_wmax, g_dop[g_dop_pick].id, g_tpl[g_tpl_pick].off, w[0], w[1], w[2], w[3], w[5]);
            }
        }
        if (!natural_done) { /* 0.11.3: no random fallback any more. Without the game's templates nothing is rolled. */
            api->log("gem_chalice: roll refused: the game's gem templates are not loaded yet");
            msg_t("Gem data not loaded yet: open the gem list once and try again", "혈석 데이터가 아직 로드되지 않음: 혈석 목록을 한 번 열고 다시 시도하세요", 3.0f);
            return;
        }
        for (int k = 0; k < 6; ++k) e1[k] = -1;
        e1[0] = out[0]; e1[1] = out[1]; e1[2] = out[3]; e1[3] = out[2]; /* main, other, 0.11.1 second other, curse; a missing one leaves a gap that is packed below */
        curse_note = out[2] < 0 ? "none" : (g_lock[2] && old[2] >= 0) ? "locked" : natural_done ? "natural" : "rolled";
    }
    { /* no gaps, packed from the first slot */
        int32_t pk[6];
        int m = 0;
        for (int k = 0; k < 6; ++k) if (e1[k] != -1) pk[m++] = e1[k];
        for (int k = 0; k < 6; ++k) e1[k] = k < m ? pk[k] : -1;
    }
    g_base_h = g_sel; g_base_oa = oa; g_base_mask = pm; g_last_mask = m1;
    int rcs = put32(oa + 0x1c, m1);
    for (int k = 0; k < 6; ++k)
        if (e1[k] != e0[k]) rcs |= put32(oa + 0x20 + 4u * (unsigned)k, e1[k]);
    api->log("gem_chalice: ROLL curse %s locks shape %d main %d other %d curse %d", curse_note, g_lock_shape, g_lock[0], g_lock[1], g_lock[2]);
    int32_t a_m = 0, a_e[6];
    rd(oa + 0x1c, &a_m, 4);
    for (int k = 0; k < 6; ++k) { a_e[k] = -1; rd(oa + 0x20 + 4u * (unsigned)k, &a_e[k], 4); }
    api->log("gem_chalice: ROLL handle 0x%08x obj 0x%llx families main %d other %d curse %d | mask %d -> %d | effects %d %d %d %d %d %d -> %d %d %d %d %d %d (write rc-or %d) odds_up %d",
             (unsigned)g_sel, (unsigned long long)oa, g_fn[0], g_fn[1], g_fn[2], (int)m0, (int)a_m, (int)e0[0], (int)e0[1], (int)e0[2],
             (int)e0[3], (int)e0[4], (int)e0[5], (int)a_e[0], (int)a_e[1], (int)a_e[2], (int)a_e[3], (int)a_e[4], (int)a_e[5], rcs, g_oddsup);
    { /* 0.3.9: the marks of this roll, tied to what the gem holds now */
        g_mk_h = g_sel; g_mk_mask = a_m;
        for (int k = 0; k < 6; ++k) { g_mk_e[k] = a_e[k]; g_mk_ooe[k] = 0; }
        g_mk_oos = g_roll_oos;
        for (int c = 0; c < 2; ++c) if (rf[c] && ro[c] >= 0) for (int k = 0; k < 6; ++k) if (e1[k] == ro[c]) g_mk_ooe[k] = 1;
    }
    pay(&cost);
    msg_t("Rolled (refresh the list to see it there)", "굴렸습니다 (목록을 새로고침하면 보입니다)", 3.0f);
    update_gem_page(); /* values only: the cursor stays on the row; the "Change shape to" pick stays where the user left it */
}

/* Logs every effect the game can name: "gem_chalice: table <id> class <0 main/1 other/2 curse> <the game's own text, value included>".
 * The README's level / value table is built from this, so the numbers are the game's, not typed in by hand. */
static void dump_table(void) {
    static uint32_t ids[20000];
    size_t cnt = 0;
    if (api->param_ids("GemeffectParam", ids, 20000, &cnt) != 0 || cnt > 20000) {
        api->log("gem_chalice: table: GemeffectParam is not loaded (load a character first)");
        msg_t("Load a character first", "먼저 캐릭터를 불러오세요", 3.0f);
        return;
    }
    int shown = 0;
    for (size_t i = 0; i < cnt; ++i) {
        char t[120];
        if (ids[i] < 100 || ids[i] >= 1000000) continue; /* 7-digit ids are Caryll runes */
        effect_name((int32_t)ids[i], t, sizeof t);
        if (!t[0]) continue;
        api->log("gem_chalice: table %u class %d %s", (unsigned)ids[i], effect_class((int32_t)ids[i]), t);
        ++shown;
    }
    api->log("gem_chalice: table done, %d named effects of %d rows", shown, (int)cnt);
    msg_t("Effect table written to the log", "효과표를 로그에 썼습니다", 3.0f);
}

/* Row changes from the menus (the lock target); the key may carry a prefix. */
static void on_act(const char* action, void* user);
static void dump_goods(void);
static void dump_table(void);
static void on_opt(const char* key, const char* value, void* user) {
    (void)user;
    if (!key || !value) return;
    char nk[128];
    key = page_norm(key, nk, sizeof nk);
    const size_t kl = strlen(key);
    {
        const char* bd = strrchr(key, '.');
        bd = bd ? bd + 1 : key;
        const char* bs = strrchr(bd, '/');
        bd = bs ? bs + 1 : bd;
#ifdef GEM_DEBUG_HOTKEY /* 0.3.8: a release build has no way to switch the cost off, not even by a config key */
        if (strcmp(bd, "cost_on") == 0) {
            g_cost_on = !(strcmp(value, "false") == 0 || strcmp(value, "0") == 0);
            api->log("gem_chalice: cost_on = %d", g_cost_on);
            return;
        }
#endif
        if (strcmp(bd, "odds_up") == 0) { /* the checkbox on the plugin screen */
            g_oddsup = !(strcmp(value, "false") == 0 || strcmp(value, "0") == 0);
            api->log("gem_chalice: odds_up = %d", g_oddsup);
            return;
        }
        if (strcmp(bd, "shape_up") == 0) { /* 0.3.7: the checkbox on the plugin screen */
            g_shapeup = !(strcmp(value, "false") == 0 || strcmp(value, "0") == 0);
            api->log("gem_chalice: shape_up = %d", g_shapeup);
            return;
        }
        if (strcmp(bd, "debug_log") == 0) { /* the checkbox on the plugin screen */
            const int on = !(strcmp(value, "false") == 0 || strcmp(value, "0") == 0);
            g_debug = on;
            api->log("gem_chalice: debug_log = %d", on);
            if (on) { dump_goods(); dump_table(); }
            return;
        }
    }
    {
        const char* b0 = strrchr(key, '/');
        b0 = b0 ? b0 : key - 1;
        if (strncmp(key, "gem/", 4) == 0 || (b0 >= key + 3 && strncmp(b0 - 3, "gem", 3) == 0)) {
            char a[16];
            snprintf(a, sizeof a, "gem/%s", b0 + 1);
            if (strcmp(a, "gem/lvl") == 0 || strcmp(a, "gem/shp") == 0 || (a[4] == 'e' && a[5] >= '0' && a[5] <= '5' && !a[6])) { on_act(a, 0); return; }
        }
    }
    {
        const char* b = strrchr(key, '/');
        b = b ? b + 1 : key;
        const int on = strcmp(value, "true") == 0 || strcmp(value, "1") == 0 || strcmp(value, "on") == 0 || strcmp(value, "On") == 0;
        if (strncmp(b, "lock", 4) == 0) {
            if (strcmp(b, "lockshape") == 0) g_lock_shape = on;
            else if (strcmp(b, "locklevel") == 0) g_lock_level = on;
            else if (b[4] >= '0' && b[4] <= '2' && !b[5]) g_lock[b[4] - '0'] = on;
            api->log("gem_chalice: %s = %d (shape %d, main %d, other %d, curse %d)", b, on, g_lock_shape, g_lock[0], g_lock[1], g_lock[2]);
            update_gem_page(); /* the locked rows are marked in their values */
            return;
        }
    }
    if (kl >= 7 && strcmp(key + kl - 7, "chalice") == 0) { /* gem_chalice: the chalice choice (the shown name, in either language) */
        int fs = -1;
        for (int i = 0; i < FAM_N; ++i) if (strcmp(value, k_fam_ko[i]) == 0 || strcmp(value, k_fam_en[i]) == 0) { fs = i; break; }
        g_fam_sel = fs;
        chal_set(-1); /* the member chalice is picked at every roll (natural_roll) */
        api->log("gem_chalice: chalice family choice %d (%s)", fs, fs >= 0 ? k_fam_en[fs] : "none");
        return;
    }
    if (kl >= 7 && strcmp(key + kl - 7, "ltarget") == 0) { /* the lock target: only remembered, the row shows it itself */
        ltarget_en(value, g_lsel, sizeof g_lsel);
        api->log("gem_chalice: lock target %s (shown '%s')", g_lsel, value);
        return;
    }
}

/* 0.10.25 DIAGNOSTIC: logs the inventory entries of the workshop materials (goods 3000 Blood Stone Shard, 3010 Twin shards, 3020 Chunk, 3030 Blood Rock; EquipMtrlSetParam),
 * all four u32 of each 16-byte entry and the type nibble, to find where the amount is. Nothing is written. */
static void dump_goods(void) {
    const uint64_t inv = inventory();
    if (!inv) { msg_t("Load a character first", "먼저 캐릭터를 불러오세요", 3.0f); return; }
    const uint32_t cnt = rd32(inv + 0x34c), last = rd32(inv + 0x3b0);
    const uint64_t lists[2] = {rd64(inv + 0x380), rd64(inv + 0x370)};
    int found = 0;
    for (int w = 0; w < 2; ++w) {
        const uint64_t list = lists[w];
        const int32_t cn = w ? (int32_t)(last + 1 - cnt) : (int32_t)cnt;
        if (!list || cn <= 0 || cn > 0x2000) continue;
        for (int32_t i = 0; i < cn; ++i) {
            uint32_t e[4];
            if (rd(list + 16u * (uint32_t)i, e, 16) != 0) break;
            const uint32_t id = e[1] & 0x0fffffffu;
            if (id == 3000 || id == 3010 || id == 3020 || id == 3030) {
                api->log("gem_chalice: GOODS list%d #%d goods %u nibble %u e0=0x%08x e1=0x%08x e2=0x%08x e3=0x%08x (%u %u)", w + 1, (int)i, (unsigned)id, (unsigned)(e[1] >> 28), (unsigned)e[0], (unsigned)e[1], (unsigned)e[2], (unsigned)e[3], (unsigned)e[2], (unsigned)e[3]);
                ++found;
            }
        }
    }
    api->log("gem_chalice: GOODS dump done, %d workshop-material entries", found);
    msg_t(found ? "Material entries written to the log" : "No workshop materials carried", found ? "재료 항목을 로그에 썼습니다" : "가진 공방 재료가 없습니다", 3.0f);
}

/* 0.10.26 TEST: takes ONE Blood Stone Shard (goods 3000) by lowering the amount (3rd u32 of its 16-byte inventory entry, read as e2 in the 0.10.25 log) by 1.
 * It never goes below 1 (the entry is not removed). Logs before / after. To see whether the inventory screen and a save agree with the new amount. */

static void on_act(const char* action, void* user) {
    (void)user;
    char na[128];
    action = page_norm(action, na, sizeof na);
    { /* 0.3.4: a chalice row of the first page: pick it and fill the gem list it opens */
        const char* a = strncmp(action, "gems/", 5) == 0 ? action + 5 : action;
        if (a[0] == 'c' && a[1] >= '0' && a[1] < '0' + FAM_N && !a[2]) {
            g_fam_sel = a[1] - '0';
            chal_set(-1);
            api->log("gem_chalice: chalice choice %d (%s)", g_fam_sel, k_fam_en[g_fam_sel]);
            refresh();
            return;
        }
    }
    if (strcmp(action, "refresh") == 0 || strcmp(action, "list/refresh") == 0) {
        refresh();
        return;
    }
    if (strncmp(action, "list/g", 6) == 0) { /* a list row: remember its handle and fill its page */
        const unsigned i = (unsigned)strtoul(action + 6, 0, 10);
        if (i < MAX_ROWS && g_hnd[i]) {
            g_sel = g_hnd[i];
            g_lock[0] = g_lock[1] = g_lock[2] = 0;
            g_lock_shape = 0;
            g_lock_level = 0;
            api->log("gem_chalice: selected row %u handle 0x%08x", i, (unsigned)g_sel);
            fill_gem_page();
        }
        return;
    }
    if (strcmp(action, "gem/lvl") == 0 || strcmp(action, "gem/shp") == 0 || (strncmp(action, "gem/e", 5) == 0 && action[5] >= '0' && action[5] <= '5' && !action[6])) {
        if (action[4] == 'l') g_lock_level = !g_lock_level; /* a press on a row locks / unlocks it */
        else if (action[4] == 's') g_lock_shape = !g_lock_shape;
        else {
            uint64_t oa;
            int32_t mask, ef[6];
            gem_read(&oa, &mask, ef);
            const int k = action[5] - '0';
            if (oa && ef[k] >= 0 && ef[k] < 1000000) { const int c = effect_class(ef[k]); g_lock[c] = !g_lock[c]; }
        }
        api->log("gem_chalice: %s pressed (level %d, shape %d, main %d, other %d, curse %d)", action + 4, g_lock_level, g_lock_shape, g_lock[0], g_lock[1], g_lock[2]);
        fill_gem_page();
        return;
    }
    if (strcmp(action, "gem/lapply") == 0) {
        uint64_t oa;
        int32_t mask, ef[6];
        gem_read(&oa, &mask, ef);
        int now = -1;
        if (strcmp(g_lsel, "Level") == 0) now = g_lock_level = !g_lock_level;
        else if (strcmp(g_lsel, "Shape") == 0) now = g_lock_shape = !g_lock_shape;
        else if (oa) {
            int c = -1;
            if (strcmp(g_lsel, "Curse") == 0) c = 2;
            else if (strncmp(g_lsel, "Effect ", 7) == 0) {
                const int k = atoi(g_lsel + 7) - 1;
                if (k >= 0 && k < 6 && ef[k] >= 0 && ef[k] < 1000000) c = effect_class(ef[k]);
            }
            if (c >= 0 && c <= 2) now = g_lock[c] = !g_lock[c];
        }
        api->log("gem_chalice: lock apply %s -> %d (level %d, shape %d, main %d, other %d, curse %d)", g_lsel, now, g_lock_level, g_lock_shape, g_lock[0], g_lock[1], g_lock[2]);
        if (now < 0) msg_t("Nothing to lock: refresh the list", "잠글 것이 없음: 목록을 새로고침하세요", 3.0f);
        else msg_t(now ? "Locked" : "Unlocked", now ? "잠금" : "잠금 해제", 1.5f);
        fill_gem_page();
        return;
    }
    if (strcmp(action, "gem/roll") == 0) {
        roll_gem();
        return;
    }
    if (strncmp(action, "gem/set", 7) == 0) {
        const int m = (int)strtol(action + 7, 0, 10);
        if (m == 1 || m == 2 || m == 4 || m == 8 || m == 63) set_shape(m);
    }
}

#define GEM_AUTHOR "bmbbj8022BB"
BB_PLUGIN_EXPORT const BbPluginInfo bb_plugin_info = {BB_PLUGIN_API_VERSION, BB_PLUGIN_GAMEPLAY, "gem_chalice", "Blood Gem Menu (Chalice)", "0.3.10", GEM_AUTHOR,
    "Blood Gem Menu with a chalice choice: the dice follow the picked chalice (its design pool, level window, shape odds). Based on gem_menu 0.11.21. Do not load together with gem_menu."};

/* 0.11.9: BB_OPT_INFO rows show only on an in-game menu page, never on the launcher's plugin card, so the tables are HEADING rows (label + help text, both shown on the card). */
BB_PLUGIN_EXPORT const BbOption bb_plugin_options[] = {
    {BB_OPT_BOOL | BB_OPT_LIVE, "odds_up", "Boost option change", "On: where a slot can give an effect from outside the chalice's own groups, it does so at least 30% of the time. Shape and cost stay the same. Off: the game's own odds.", "false"},
    {BB_OPT_BOOL | BB_OPT_LIVE, "shape_up", "Boost shape change", "On: a shape other than the chalice's main shape comes up at least 20% of the time (shape lock off). Cost stays the same. Off: the game's own odds.", "false"},
    {BB_OPT_BOOL | BB_OPT_LIVE, "debug_log", "Write a debug log", "On: writes extra details to the log (every template, effect names, the carried materials and the effect table). Off: only the roll results and their costs. Switch it on for a bug report.", "false"},
    {BB_OPT_HEADING, "g_how", "How the dice work", "Roll the dice on a carried gem: new shape, effects and levels like the game's own templates. Gems with rune effects cannot be rolled."},
    {BB_OPT_HEADING, "i_band", "Level bands", "A gem stays in its level band and never rolls into a higher one. Bands: 5-7 / 8-9 / 10-12 / 13-14 / 15-17 / 18-20."},
    {BB_OPT_HEADING, "i_oth", "Effect count", "A gem has 1, 2 or 3 effects: the game's template decides (see the chances below)."},
    {BB_OPT_HEADING, "i_shape", "Circle / droplet gems", "A circle or droplet gem keeps its shape and is rolled only among the game's templates that can make that shape (with or without a curse)."},
    {BB_OPT_HEADING, "g_cost", "Cost of a roll", "Paid per roll by the gem's current level, taken after a roll that worked. A roll that is refused costs nothing."},
    {BB_OPT_HEADING, "i_k1", "Level 1-12", "1000 blood echoes."},
    {BB_OPT_HEADING, "i_k2", "Level 13-14", "1000 blood echoes + 3 Blood Stone Shards."},
    {BB_OPT_HEADING, "i_k3", "Level 15-17", "10000 blood echoes + 5 Twin Blood Stone Shards + 1 insight."},
    {BB_OPT_HEADING, "i_k4", "Level 18-20", "20000 blood echoes + 1 Blood Stone Chunk + 2 insight."},
    {BB_OPT_HEADING | BB_OPT_PANEL | BB_OPT_MENU, "gems", "Blood Gems", "The Blood Gems you carry.", "Blood Gems"},
    {BB_OPT_ACTION | BB_OPT_OPEN | BB_OPT_LIVE, "c0", "Pthumeru", "Roll with this chalice.", "list0"},
    {BB_OPT_ACTION | BB_OPT_OPEN | BB_OPT_LIVE, "c1", "Hintertomb", "Roll with this chalice.", "list1"},
    {BB_OPT_ACTION | BB_OPT_OPEN | BB_OPT_LIVE, "c2", "Loran", "Roll with this chalice.", "list2"},
    {BB_OPT_ACTION | BB_OPT_OPEN | BB_OPT_LIVE, "c3", "Isz", "Roll with this chalice.", "list3"},
    {BB_OPT_HEADING | BB_OPT_PANEL | BB_OPT_SUBPAGE, "list0", "Blood Gems (Pthumeru)", "The Blood Gems you carry.", 0},
    {BB_OPT_ACTION | BB_OPT_LIVE, "refresh", "Refresh list", "Reads the carried Blood Gems.", 0},
    {BB_OPT_HEADING | BB_OPT_PANEL | BB_OPT_SUBPAGE, "list1", "Blood Gems (Hintertomb)", "The Blood Gems you carry.", 0},
    {BB_OPT_ACTION | BB_OPT_LIVE, "refresh", "Refresh list", "Reads the carried Blood Gems.", 0},
    {BB_OPT_HEADING | BB_OPT_PANEL | BB_OPT_SUBPAGE, "list2", "Blood Gems (Loran)", "The Blood Gems you carry.", 0},
    {BB_OPT_ACTION | BB_OPT_LIVE, "refresh", "Refresh list", "Reads the carried Blood Gems.", 0},
    {BB_OPT_HEADING | BB_OPT_PANEL | BB_OPT_SUBPAGE, "list3", "Blood Gems (Isz)", "The Blood Gems you carry.", 0},
    {BB_OPT_ACTION | BB_OPT_LIVE, "refresh", "Refresh list", "Reads the carried Blood Gems.", 0},
    {BB_OPT_HEADING | BB_OPT_PANEL | BB_OPT_SUBPAGE, "gem0", "Blood Gem (Pthumeru)", "Change the shape of this gem.", 0},
    {BB_OPT_HEADING | BB_OPT_PANEL | BB_OPT_SUBPAGE, "gem1", "Blood Gem (Hintertomb)", "Change the shape of this gem.", 0},
    {BB_OPT_HEADING | BB_OPT_PANEL | BB_OPT_SUBPAGE, "gem2", "Blood Gem (Loran)", "Change the shape of this gem.", 0},
    {BB_OPT_HEADING | BB_OPT_PANEL | BB_OPT_SUBPAGE, "gem3", "Blood Gem (Isz)", "Change the shape of this gem.", 0},
    {0}};

BB_PLUGIN_EXPORT int bb_plugin_image(const BbHostApi* host) {
    if (host->version < 29 || host->size < sizeof(BbHostApi)) return 1;
    api = host;
    g_gem_vtable = api->guest_addr(0x5336180ull + 0x400000ull);
    (void)g_gem_vtable;
    {
        { const char* oc = api->config("gem_chalice.odds_up"); g_oddsup = (oc && oc[0] && strcmp(oc, "true") == 0) ? 1 : 0; api->log("gem_chalice: odds_up %d (config '%s')", g_oddsup, oc ? oc : ""); }
        { const char* sc = api->config("gem_chalice.shape_up"); g_shapeup = (sc && sc[0] && strcmp(sc, "true") == 0) ? 1 : 0; }
        { const char* dc = api->config("gem_chalice.debug_log"); g_debug = (dc && dc[0] && strcmp(dc, "true") == 0) ? 1 : 0; }
    }
    api->on_frame(frame_cb, 0);
    api->on_option("gem_chalice", on_opt, 0);
    return api->on_action("gem_chalice", on_act, 0);
}

BB_PLUGIN_EXPORT int bb_plugin_init(const BbHostApi* host) {
    (void)host;
    return 0;
}
