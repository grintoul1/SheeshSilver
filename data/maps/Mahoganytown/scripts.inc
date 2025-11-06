.set LOCALID_MAHOGANY_MERCHANT, 3
.set LOCALID_MAHOGANY_DARACH, 10
.set LOCALID_MAHOGANY_CAITLIN, 11
.set LOCALID_MAHOGANY_CAITLIN_POKEMON, 12

Mahoganytown_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Mahoganytown_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Mahoganytown_OnFrame
	.byte 0

Mahoganytown_OnLoad::
	call_if_ge VAR_MAHOGANY_TOWN_STATE, 13, MahoganyTown_EventScript_FixTree
	end

MahoganyTown_EventScript_FixTree::
	setmetatile 18, 8, 0x378, FALSE
	setmetatile 19, 8, 0x379, FALSE
	end

Mahoganytown_OnFrame::
	map_script_2 VAR_SAFARI_ZONE_GATE_STATE, 1, Mahoganytown_EventScript_SafariZoneTrigger
	.2byte 0

Mahoganytown_EventScript_SafariZoneTrigger::
	lock
	pokenavcall MahoganyTown_Text_Baoba
	waitmessage
	delay 30
	setvar VAR_SAFARI_ZONE_GATE_STATE, 2
	release
	end

MahoganyTown_EventScript_TownTrigger::
	clearflag FLAG_HIDE_LAKE_OF_RAGE_GYARADOS
	clearflag FLAG_HIDE_MAHOGANY_TOWN_FATMAN
	clearflag FLAG_HIDE_MAHOGANY_ROCKETS
	clearflag FLAG_GOT_TM_FROM_MAHOGANY_COP
	clearflag FLAG_GOT_BLACK_BELT
	clearflag FLAG_ROCKETHIDEOUT_SWITCH
	clearflag FLAG_HIDE_ROCKETHIDEOUT2_LANCE_DRAGONITE
	clearflag FLAG_HIDE_ROCKETHIDEOUT2_GATE
	clearflag FLAG_HIDE_ROCKETHIDEOUT3_GATE
	clearflag FLAG_GOT_PASSWORD_FROM_ETO
	clearflag FLAG_GOT_PASSWORD_FROM_GRUNTF 
	clearflag FLAG_HIDE_ROCKETHIDEOUT3_MURKROW
	clearflag FLAG_HIDE_ROCKETHIDEOUT3_GIOVANNI
	clearflag FLAG_HIDE_ROCKETHIDEOUT_ELECTRODE1 
	clearflag FLAG_HIDE_ROCKETHIDEOUT_ELECTRODE2
	clearflag FLAG_HIDE_ROCKETHIDEOUT_ELECTRODE3 
	clearflag FLAG_GOT_HIDDEN_POWER
	clearflag FLAG_HIDE_ICE_PATH_KIMONO
	clearflag FLAG_HIDE_CLIFF_EDGE_GATE_ENGINEERS

	setflag FLAG_VISITED_MAHOGANY_TOWN
	setflag FLAG_HIDE_LAKE_OF_RAGE_LANCE
	setflag FLAG_HIDE_MAHOGANY_TOWN_SHOP_NPCS
	setflag FLAG_HIDE_MAHOGANY_COP
	setflag FLAG_HIDE_ROCKETHIDEOUT_ROCKETS
	setflag FLAG_HIDE_ROCKETHIDEOUT3_SILVER
	setflag FLAG_HIDE_ROCKETHIDEOUT3_PETREL
	setflag FLAG_HIDE_ROCKETHIDEOUT2_MURKROWSTAIRS
	setflag FLAG_HIDE_ROCKETHIDEOUT2_MURKROWGATE
	setflag FLAG_HIDE_ROCKETHIDEOUT3_MURKROWSTAIRS
	setflag FLAG_HIDE_ROCKETHIDEOUT2_ARIANA_AND_GRUNT
	setflag FLAG_HIDE_MAHOGANY_TOWN_FRONTIER_NPCS

	setvar VAR_ROCKET_HIDEOUT_STATUE_1, 0
	setvar VAR_ROCKET_HIDEOUT_STATUE_2, 0
	setvar VAR_ROCKET_HIDEOUT_STATUE_3, 0
	setvar VAR_ROCKET_HIDEOUT_STATUE_4, 0
	setvar VAR_ROCKET_HIDEOUT_STATUE_5, 0
	setvar VAR_ROCKET_PASSWORD, 0
	setvar VAR_ELECTRODES_FAINTED, 0
	setvar VAR_LAKE_OF_RAGE_FISHERMAN, 0
	setvar VAR_ICE_PATH_STATE, 0
	setvar VAR_ROUTE27_BAOBA_CALL, 0
	setvar VAR_ALL_B2B_STATE, 1

	setvar VAR_MAHOGANY_TOWN_STATE, 1

	@blackthorn flagheap
	setvar VAR_BLACKTHORN_CITY_STATE, 1
    setflag FLAG_HIDE_DRAGONS_DEN_CAVERN_SILVER
	setflag FLAG_HIDE_DRAGONS_DEN_CAVERN_CLAIR
	setflag FLAG_HIDE_DRAGONS_DEN_CAVERN_LANCE
	setflag FLAG_HIDE_DRAGONS_DEN_SHRINE_CLAIR
	clearflag FLAG_GOT_SPELL_TAG
	clearflag FLAG_GOT_DRATINI
	setvar VAR_BLACKTHORN_GYM_STATE, 0
	setvar VAR_DRAGONS_DEN_QUIZ, 0
	end

MahoganyTown_EventScript_MerchantTrigger::
	lock
	turnobject LOCALID_MAHOGANY_MERCHANT, DIR_SOUTH
	playse SE_PIN
	applymovement LOCALID_MAHOGANY_MERCHANT, Common_Movement_ExclamationMark
	delay 60
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 14, MahoganyTown_EventScript_WalkUp2
	call_if_eq VAR_TEMP_1, 13, MahoganyTown_EventScript_WalkUp1
	showmoneybox 0, 0
	msgbox MahoganyTown_Text_RageCandyBarMerchantTryOne, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, MahoganyTown_EventScript_MerchantRefused
	checkmoney 300, 0
	goto_if_eq VAR_RESULT, FALSE, MahoganyTown_EventScript_MerchantBroke
	removemoney 300
	updatemoneybox 0
	playse SE_SHOP
	msgbox MahoganyTown_Text_RageCandyBarMerchantSavorIt, MSGBOX_DEFAULT
	giveitem ITEM_RAGE_CANDY_BAR
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	hidemoneybox
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 30, MahoganyTown_EventScript_PushPlayer
	release
	end

MahoganyTown_EventScript_WalkUp1::
	applymovement OBJ_EVENT_ID_PLAYER, MahoganyTown_Movement_PlayerMerchant1
	waitmovement 0
	return

MahoganyTown_EventScript_WalkUp2::
	applymovement OBJ_EVENT_ID_PLAYER, MahoganyTown_Movement_PlayerMerchant2
	waitmovement 0
	return

MahoganyTown_EventScript_Merchant::
	lock
	faceplayer
	goto_if_eq VAR_MAHOGANY_TOWN_STATE, 17, MahoganyTown_EventScript_MerchantAfter
	showmoneybox 0, 0
	msgbox MahoganyTown_Text_RageCandyBarMerchantTryOne, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, MahoganyTown_EventScript_MerchantRefused
	checkmoney 300, 0
	goto_if_eq VAR_RESULT, FALSE, MahoganyTown_EventScript_MerchantBroke
	removemoney 300
	updatemoneybox 0
	msgbox MahoganyTown_Text_RageCandyBarMerchantSavorIt, MSGBOX_DEFAULT
	giveitem ITEM_RAGE_CANDY_BAR
	hidemoneybox
	closemessage
	release
	end

MahoganyTown_EventScript_MerchantRefused::
	msgbox MahoganyTown_Text_RageCandyBarMerchantRefused, MSGBOX_DEFAULT
	closemessage
	hidemoneybox
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 30, MahoganyTown_EventScript_PushPlayer
	release
	end

MahoganyTown_EventScript_MerchantBroke::
	msgbox MahoganyTown_Text_RageCandyBarMerchantNotEnoughMoney, MSGBOX_DEFAULT
	closemessage
	hidemoneybox
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 30, MahoganyTown_EventScript_PushPlayer
	release
	end

MahoganyTown_EventScript_NotEnoughSpace:
	msgbox MahoganyTown_Text_RageCandyBarMerchantRefused, MSGBOX_DEFAULT
	closemessage
	hidemoneybox
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 30, MahoganyTown_EventScript_PushPlayer
	release
	return

MahoganyTown_EventScript_MerchantAfter::
	msgbox MahoganyTown_Text_RageCandyBarMerchantSoldOut, MSGBOX_DEFAULT
	closemessage
	release
	end

MahoganyTown_EventScript_PushPlayer::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkLeft1
	waitmovement 0
	return

MahoganyTown_EventScript_Gramps::
	lock
	faceplayer
	goto_if_eq VAR_MAHOGANY_TOWN_STATE, 6, MahoganyTown_EventScript_GrampsAfter
	msgbox MahoganyTown_Text_Gramps, MSGBOX_DEFAULT
	closemessage
	release
	end

MahoganyTown_EventScript_GrampsAfter::
	msgbox MahoganyTown_Text_GrampsClearedRocketHideout, MSGBOX_DEFAULT
	closemessage
	release
	end

MahoganyTown_EventScript_Fisher::
	lock
	faceplayer
	msgbox MahoganyTown_Text_Fisher, MSGBOX_DEFAULT
	closemessage
	release
	end

MahoganyTown_EventScript_Lass::
	lock
	faceplayer
	msgbox MahoganyTown_Text_Lass, MSGBOX_DEFAULT
	closemessage
	release
	end

MahoganyTown_EventScript_Sign::
	lock
	msgbox MahoganyTown_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

MahoganyTown_EventScript_CandybarSign::
	lock
	msgbox MahoganyTown_Text_RagecandybarSign, MSGBOX_SIGN
	closemessage
	release
	end

MahoganyTown_EventScript_GymSign::
	lock
	msgbox MahoganyTown_Text_GymSign, MSGBOX_SIGN
	closemessage
	release
	end

MahoganyTown_Movement_PlayerMerchant1:
	walk_up
	step_end

MahoganyTown_Movement_PlayerMerchant2:
	walk_up
	walk_up
	step_end

MahoganyTown_Text_RageCandyBarMerchantTryOne:
	.string "Hiya, kid!\p"
	.string "I see you're new in MAHOGANY TOWN.\p"
	.string "Since you're new, you should try a\n"
	.string "yummy RAGECANDYBAR!\p"
	.string "Right now, it can be yours for just\n"
	.string "¥300! Want one?$"

MahoganyTown_Text_RageCandyBarMerchantSavorIt:
    .string "Good! Savor it!$"

MahoganyTown_Text_RageCandyBarMerchantNotEnoughMoney:
    .string "You don't have enough money.$"

MahoganyTown_Text_RageCandyBarMerchantRefused:
    .string "Oh, fine then…$"

MahoganyTown_Text_RageCandyBarMerchantSoldOut:
    .string "RAGECANDYBAR's sold out.\p"
    .string "I'm packing up. Don't bother me,\n"
    .string "kiddo.$"

MahoganyTown_Text_Gramps:
    .string "Are you off to see the GYARADOS\n"
    .string "rampage at the LAKE?$"

MahoganyTown_Text_GrampsClearedRocketHideout:
    .string "MAGIKARP have returned to LAKE\n"
    .string "OF RAGE.\p"
    .string "That should be good news for the\n"
    .string "anglers there.$"

MahoganyTown_Text_Fisher:
    .string "Since you came this far, take the\n"
    .string "time to do some sightseeing.\p"
    .string "You should head north and check\n"
    .string "out LAKE OF RAGE right now.$"

MahoganyTown_Text_Lass:
    .string "Visit Grandma's shop. She sells\n"
    .string "stuff that nobody else has.$"

MahoganyTown_Text_Sign:
    .string "MAHOGANY TOWN\p"
    .string "Welcome to the Home of the Ninja$"

MahoganyTown_Text_RagecandybarSign:
    .string "While visiting MAHOGANY TOWN, try\n"
    .string "a RAGECANDYBAR!$"

MahoganyTown_Text_GymSign:
    .string "MAHOGANY TOWN POKéMON GYM\p"
    .string "LEADER: PRYCE\p"
    .string "The Teacher of Winter's Harshness$"

MahoganyTown_Text_Baoba:
	.string "{PLAYER}!\p"
	.string "This is WARDEN BAOBA.\p"
	.string "Sorry to have kept you waiting.\n"
	.string "We've finally opened the\l"
	.string "SAFARI ZONE!\p"
	.string "Do you know where it is?\p"
	.string "You know the GATE inside the cavern\n"
	.string "in CIANWOOD CITY?\p"
	.string "If you go through there and walk for\n"
	.string "a short while, you should soon see\l"
	.string "the SAFARI ZONE!\p"
	.string "We're a little out of the way, but\n"
	.string "please come visit!$"







MahoganyTown_Text_CaitlinPokemonIntro:
	.string "POKEMON: Zig Zag!$"

MahoganyTown_Text_CaitlinIntro:
	.string "CAITLIN: ...$"

MahoganyTown_Text_CaitlinIntroPart2:
	.string "Darach...\p"
	.string "This person is staring at me...$"

MahoganyTown_Text_DarachPokemonIntro:
	.string "DARACH: Where we dropping bois?$"

MahoganyTown_Text_DarachPreBattleNormal:
	.string "Normal fight esketit.$"

MahoganyTown_Text_DarachWin:
	.string "Bruhhhhhhh.$"

MahoganyTown_Text_DarachNormalAfter:
	.string "DARACH: Normal L god dayum.$"

MahoganyTown_Text_CaitlinPreBattleNormal:
	.string "CAITLIN: Normal fight part TUAH.$"

MahoganyTown_Text_CaitlinWin:
	.string "What the frick...$"

MahoganyTown_Text_DarachNormalGiveNormalReward:
	.string "DARACH: ACCIO 2 POTIONS.$"

MahoganyTown_Text_DarachLeaving:
	.string "Peace nerd + fart x 69.$"

MahoganyTown_Text_CaitlinLeaving:
	.string "CAITLIN: I'm finna whip this ho.$"

MahoganyTown_Text_DarachPreBattleHard:
	.string "Hard fight esketit.$"

MahoganyTown_Text_DarachHardAfter:
	.string "DARACH: Hard L god dayum.$"

MahoganyTown_Text_CaitlinPreBattleHard:
	.string "CAITLIN: Hard fight part TUAH.$"

MahoganyTown_Text_DarachHardGiveHardReward:
	.string "DARACH: ACCIO 4 POTIONS.$"

MahoganyTown_Text_DeclineDarachChallenge:
	.string "FAK OFF M8.$"

MahoganyTown_Text_CaitlinDisappointed:
	.string "CAITLIN: Sigh............$"

MahoganyTown_EventScript_CaitlinLeave1::
	walk_right
	walk_right
	face_left
	step_end

MahoganyTown_EventScript_DarachLeave1::
	walk_down
	walk_right
	walk_right
	walk_up
	step_end

MahoganyTown_EventScript_AllLeave::
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

MahoganyTown_EventScript_CaitlinPokemonIntro::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_TOGEPI, CRY_MODE_NORMAL
	msgbox MahoganyTown_Text_CaitlinPokemonIntro, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MahoganyTown_EventScript_CaitlinIntro::
	lock
	faceplayer
	msgbox MahoganyTown_Text_CaitlinIntro, MSGBOX_DEFAULT
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_FaceUp
	waitmovement 0
	msgbox MahoganyTown_Text_CaitlinIntroPart2, MSGBOX_DEFAULT
	faceplayer
	closemessage
	release
	end

MahoganyTown_EventScript_DarachIntro::
	msgbox MahoganyTown_Text_DarachPokemonIntro, MSGBOX_DEFAULT
	multichoice 20, 6, MULTI_DAHLIACHALLENGE, FALSE 
	switch VAR_RESULT
	case 0, MahoganyTown_EventScript_DarachCaitlinBattleNormal
	case 1, MahoganyTown_EventScript_DarachCaitlinBattleHard
	case MULTI_B_PRESSED, MahoganyTown_EventScript_DeclineDarachChallenge
	goto MahoganyTown_EventScript_DeclineDarachChallenge

MahoganyTown_EventScript_DarachCaitlinBattleNormal::
	msgbox MahoganyTown_Text_DarachPreBattleNormal, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_CYNDAQUIL_1, MahoganyTown_Text_DarachWin
	msgbox MahoganyTown_Text_DarachNormalAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_WalkInPlaceRight
	waitmovement 0
	msgbox MahoganyTown_Text_CaitlinPreBattleNormal, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_WalkRight1
	applymovement LOCALID_MAHOGANY_CAITLIN_POKEMON, Common_Movement_WalkRight1
	waitmovement 0
	waitmovement 0
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_FaceUp
	applymovement LOCALID_MAHOGANY_CAITLIN_POKEMON, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	waitmovement 0
	waitmovement 0
	trainerbattle_no_intro TRAINER_RIVAL_TOTODILE_1, MahoganyTown_Text_CaitlinWin
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_MAHOGANY_DARACH, Common_Movement_WalkInPlaceRight
	waitmovement 0
	waitmovement 0
	msgbox MahoganyTown_Text_DarachNormalGiveNormalReward, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 2
	msgbox MahoganyTown_Text_DarachLeaving, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_WalkInPlaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	waitmovement 0
	msgbox MahoganyTown_Text_CaitlinLeaving, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_CAITLIN, MahoganyTown_EventScript_CaitlinLeave1
	applymovement LOCALID_MAHOGANY_CAITLIN_POKEMON, MahoganyTown_EventScript_CaitlinLeave1
	waitmovement 0
	waitmovement 0
	applymovement LOCALID_MAHOGANY_DARACH, MahoganyTown_EventScript_DarachLeave1
	waitmovement 0
	applymovement LOCALID_MAHOGANY_DARACH, Common_Movement_WalkRight1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	delay 14
	applymovement LOCALID_MAHOGANY_DARACH, MahoganyTown_EventScript_AllLeave
	applymovement LOCALID_MAHOGANY_CAITLIN, MahoganyTown_EventScript_AllLeave
	applymovement LOCALID_MAHOGANY_CAITLIN_POKEMON, MahoganyTown_EventScript_AllLeave
	waitmovement 0
	waitmovement 0
	waitmovement 0
	setflag FLAG_HIDE_MAHOGANY_TOWN_FRONTIER_NPCS
	removeobject LOCALID_MAHOGANY_DARACH
	removeobject LOCALID_MAHOGANY_CAITLIN
	removeobject LOCALID_MAHOGANY_CAITLIN_POKEMON
	release
	end

MahoganyTown_EventScript_DarachCaitlinBattleHard::
	msgbox MahoganyTown_Text_DarachPreBattleHard, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_CHIKORITA_1, MahoganyTown_Text_DarachWin
	msgbox MahoganyTown_Text_DarachHardAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_WalkInPlaceRight
	waitmovement 0
	msgbox MahoganyTown_Text_CaitlinPreBattleHard, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_WalkRight1
	applymovement LOCALID_MAHOGANY_CAITLIN_POKEMON, Common_Movement_WalkRight1
	waitmovement 0
	waitmovement 0
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_FaceUp
	applymovement LOCALID_MAHOGANY_CAITLIN_POKEMON, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	waitmovement 0
	waitmovement 0
	trainerbattle_no_intro TRAINER_RIVAL_TOTODILE_1, MahoganyTown_Text_CaitlinWin
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_MAHOGANY_DARACH, Common_Movement_WalkInPlaceRight
	waitmovement 0
	waitmovement 0
	msgbox MahoganyTown_Text_DarachHardGiveHardReward, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 4
	msgbox MahoganyTown_Text_DarachLeaving, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_WalkInPlaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	waitmovement 0
	msgbox MahoganyTown_Text_CaitlinLeaving, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_CAITLIN, MahoganyTown_EventScript_CaitlinLeave1
	applymovement LOCALID_MAHOGANY_CAITLIN_POKEMON, MahoganyTown_EventScript_CaitlinLeave1
	waitmovement 0
	waitmovement 0
	applymovement LOCALID_MAHOGANY_DARACH, MahoganyTown_EventScript_DarachLeave1
	waitmovement 0
	applymovement LOCALID_MAHOGANY_DARACH, Common_Movement_WalkRight1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	delay 14
	applymovement LOCALID_MAHOGANY_DARACH, MahoganyTown_EventScript_AllLeave
	applymovement LOCALID_MAHOGANY_CAITLIN, MahoganyTown_EventScript_AllLeave
	applymovement LOCALID_MAHOGANY_CAITLIN_POKEMON, MahoganyTown_EventScript_AllLeave
	waitmovement 0
	waitmovement 0
	waitmovement 0
	setflag FLAG_HIDE_MAHOGANY_TOWN_FRONTIER_NPCS
	removeobject LOCALID_MAHOGANY_DARACH
	removeobject LOCALID_MAHOGANY_CAITLIN
	removeobject LOCALID_MAHOGANY_CAITLIN_POKEMON
	release
	end

MahoganyTown_EventScript_DeclineDarachChallenge::
	msgbox MahoganyTown_Text_DeclineDarachChallenge, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_CAITLIN, Common_Movement_WalkInPlaceRight
	waitmovement 0
	msgbox MahoganyTown_Text_CaitlinDisappointed, MSGBOX_DEFAULT
	closemessage
	release
	end






