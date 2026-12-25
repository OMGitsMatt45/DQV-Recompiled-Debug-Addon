# Cheat overlay validation

Run `python tests/cheats/run_host_tests.py` from a Visual Studio Developer
Command Prompt. It accepts a C++20 compiler via `--cxx` and needs no ROM. It
checks settings defaults, multiplier stepping and overflow, and CMake
registration of the cheat, settings, and achievement sources.

The Windows gameplay checks used disposable saves and the upstream test
harness to send input through the normal menus.

- Open Cheats from the adventure log and from Misc in a loaded adventure.
  Change both switches and both multipliers, restart, then reset the switches
  and multipliers. Verify the values in `saves\settings.ini`.
- In a loaded adventure, confirm the four currency actions. V's caps are
  999,999 gold, 99,999,000 bank balance, 9,999,999 casino tokens, and 999 mini
  medals. Add an item with a quantity of three, then save and reload.
- Load a party with an injured hero and a fallen companion. Run Heal / revive,
  save, and verify both characters have their full HP and MP.
- Walk the same dungeon route with and without No Random Battles. Trigger a
  forced battle with the switch enabled. Check a normal victory with both
  multipliers at 1× and 4×. Compare the saved EXP and gold gains.
- Compare HP loss in ordinary battles with invincibility off and on. Repeat
  with spellcasting to check MP. The initial live test verified HP protection.

The options are stored in `saves\settings.ini`. The game's usual save process
records the results of currency, recovery, and item actions.
