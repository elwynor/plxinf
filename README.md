<pre>
                         _ _   __________      ________  __
                        (_) | / / __/  _/___  /  _/ /\ \/ /
                       / /  |/ / /_ / // __ \ / // __/\  /
                      / / /|  / __// // / / // // /_  / /
                     /_/_/ |_/_/ /___/_/ /_/___/\__/ /_/
                           ____            ____  ________
                     _____/ __ \____ ___  / __ \/ / ____/  __
                    / ___/ / / / __ `__ \/ /_/ / / __/ | |/_/
                   / /__/ /_/ / / / / / / ____/ / /____>  <
                   \___/\____/_/ /_/ /_/_/   /_/_____/_/|_|

                                 Version 6.1.0
                   By: Steve Neal, Parallax Development Corp.
                    Copyright (C) 2026 Elwynor Technologies
</pre>

## WHAT IS INFINITY COMPLEX?

 A multi-player role playing and text adventure game, set in a futuristic
 complex run by a computer called MASTER CONTROL. MASTER CONTROL is a little
 in need of some routine maintenance. There is no fixed ending: the game keeps
 evolving until the SysOp resets it. The object is to survive and prosper.

## FEATURES

 - A map of 684 rooms, which players can change as they play
 - Weapons, grenades, jetpacks and other items
 - Commies to fight and helpful characters to meet
 - Teams, high scores and player owned rooms
 - A player's manual and in-game help

## COMMANDS

 Type "?" in the game for help. The player's manual, PLXIHLP.DOC, describes
 all of the commands.

## CONFIGURATION

 Infinity Complex has one MSG file, PLXINF.MSG. Level 3 sets the keys needed
 to play, to talk and to use more than the basic commands. Level 4 has options
 such as team size, whether guests are allowed, the highest room number used
 for teleports, and the names and descriptions of the commies. Level 6 has the
 bulk of the game text.

## INSTALLATION

 Unzip the archive for your platform into your BBS server directory, add
 Infinity Complex to your menu, configure PLXINF.MSG to your liking, and start
 the BBS.

 The game is kept in PLXIRMS.DAT (the rooms), PLXILIB.DAT (signs, help topics
 and game state) and PLXIPLY.DAT (the players, empty in the archive). If you
 already run the game, do not overwrite your own data files.

## GAME HISTORY

 Infinity Complex is one of the classic games for The Major BBS, first sold
 for version 5.x (and possibly even 4.x). It was written by Steve Neal and
 sold under the Parallax TPD. It was expensive for the day - a license cost
 a whopping $400, unheard of in 1988! But it was worth it as players would
 spend hours of paid online time in the game. For whatever version, despite
 the continued popularity, the last version of the game was compiled and
 distributed for Major BBS 6.25.

 Elwynor Technologies purchased this module in 2005. It was ported to
 Worldgroup 3.2 in 2021 and to The Major BBS 10 in 2023. Version 6.1.0 (2026)
 fixes a number of long-standing bugs and adds a Worldgroup 2 release.

## LICENSE

 This project is licensed under the AGPL v3. Please see the LICENSE file for
 more details.

## CONTRIBUTING

 We welcome contributions from the community. By contributing, you agree to the
 terms outlined in the CONTRIBUTING file.

## COMPILATION

 For Worldgroup 3.2, compile with Borland C/C++ 5.0 and the Worldgroup 3.2
 development kit: "make -f PLXINF.MAK". For Major BBS v10, import this project
 folder in the isv/ subtree of Visual Studio 2026 and build for release. For
 Worldgroup 2 (DOS), compile with Borland C/C++ 4.52: "mkv2p PLXINF".

## PACKING UP

 The Dist folder holds the items packaged in PLXINF-V10.ZIP, PLXINF-WG32.ZIP
 and PLXINF-WG2.ZIP. The WG2 archive takes its data files from DOSDAT and also
 includes GALV3.DLL.
