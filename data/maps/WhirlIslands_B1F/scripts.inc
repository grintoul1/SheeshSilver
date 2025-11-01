WhirlIslands_B1F_MapScripts::
	.byte 0

WhirlIslands_B1F_EventScript_Item_Max_Revive::
	finditem ITEM_MAX_REVIVE
	end

WhirlIslands_B1F_EventScript_Item_Full_Restore::
	finditem ITEM_FULL_RESTORE
	end

WhirlIslands_B1F_EventScript_Item_PP_Max::
	finditem ITEM_PP_MAX
	end



WhirlIslands_B1F_EventScript_CrasherWake::
	trainerbattle_single TRAINER_EUGENE, WhirlIslands_B1F_Text_CrasherWakeSeen, WhirlIslands_B1F_Text_CrasherWakeBeaten
	msgbox WhirlIslands_B1F_Text_CrasherWakeAfter, MSGBOX_AUTOCLOSE
	end

WhirlIslands_B1F_Text_CrasherWakeSeen:
	.string "I just got back to OLIVINE.\p"
	.string "So how about a POKéMON battle?$"

WhirlIslands_B1F_Text_CrasherWakeBeaten:
	.string "Awaaargh!$"

WhirlIslands_B1F_Text_CrasherWakeAfter:
	.string "My POKéMON were caught and\n"
	.string "raised overseas.\p"
	.string "They're my companions on\n"
	.string "those long voyages.$"





