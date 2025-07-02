# Board encoding: 0 = empty, 1 = player1 (Red), 2 = player2 (Yellow), 3 = blue chip
int32[] board
string current_turn         # {Player1, Player2}
int32 blockers_per_player   # Number of blockers each player starts with
int32 robot_blockers_used   # Number of blockers used by the robot
string status              # "playing", "cheating", "won", "draw", "lose"
string winner               # {none, player1, player2}
string robot_player         # {player1, player2}
