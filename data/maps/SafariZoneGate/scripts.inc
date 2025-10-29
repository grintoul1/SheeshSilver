.set LOCALID_SAFARIZONEGATE_THORTON, 12

SafariZoneGate_MapScripts::
	.byte 0

SafariZoneGate_EventScript_Trigger::
	setflag FLAG_VISITED_SAFARI_ZONE_GATE
	clearflag FLAG_HIDE_SAFARIZONEGATE_THORTON
	setvar VAR_SAFARI_ZONE_GATE_STATE, 3
	setvar VAR_THORTON_STATE, 1
	end

SafariZoneGate_EventScript_BackupTrigger::
	setflag FLAG_VISITED_SAFARI_ZONE_GATE
	setvar VAR_TEMP_0, 1
	end

SafariZoneGate_EventScript_WorkerM::
	lock
	faceplayer
	msgbox SafariZone_Text_ForeignFeeling, MSGBOX_DEFAULT
	closemessage
	release
	end

SafariZoneGate_EventScript_Silent::
	lock
	faceplayer
	msgbox SafariZone_Text_SilentNPC, MSGBOX_DEFAULT
	closemessage
	release
	end

SafariZoneGate_EventScript_Kangaskhan::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KANGASKHAN, CRY_MODE_NORMAL
	msgbox SafariZone_Text_Kangaskhan, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SafariZoneGate_EventScript_Engineer::
	lock
	faceplayer
	msgbox SafariZone_Text_JigglypuffTrainer, MSGBOX_DEFAULT
	closemessage
	release
	end

SafariZoneGate_EventScript_Girl::
	lock
	faceplayer
	msgbox SafariZone_Text_FirstCatch, MSGBOX_DEFAULT
	closemessage
	release
	end

SafariZoneGate_EventScript_SlowpokeLady::
	lock
	faceplayer
	msgbox SafariZone_Text_SlowpokeFan, MSGBOX_DEFAULT
	closemessage
	release
	end


SafariZone_Text_ForeignFeeling:
	.string "SAFARI ZONE...\n"
	.string "It makes me feel like I am in a\l"
	.string "foreign country.\p"
	.string "It brings up a strange feeling.$"

SafariZone_Text_SilentNPC:
	.string "..................\p"
	.string "(I am not a talker.)$"

SafariZone_Text_Kangaskhan:
	.string "KANGASKHAN: ..................$"

SafariZone_Text_JigglypuffTrainer:
	.string "This SAFARI ZONE is great!\n"
	.string "I just kept going after POKéMON!\p"
	.string "That made my JIGGLYPUFF upset though.$"

SafariZone_Text_FirstCatch:
	.string "I have always wanted to catch my first\n"
	.string "POKéMON at the SAFARI ZONE.$"

SafariZone_Text_SlowpokeFan:
	.string "There are many POKéMON to choose from,\n"
	.string "but nothing beats the cuteness of\l"
	.string "SLOWPOKE.\p"
	.string "People often say that I look like one!$"

SafariZone_Text_CustomSystem:
	.string "You may be under the impression there\n"
	.string "is a sophisticated system to\l"
	.string "customizing the SAFARI ZONE, right?\p"
	.string "The real truth is that...$"

SafariZone_Text_Sign:
	.string "SAFARI ZONE\n"
	.string "This is where everything is thrilling.\p"
	.string "Feel free to come by and experience\n"
	.string "the wild!$"


SafariZoneGate_EventScript_IncenseClerk::
	goto_if_set FLAG_FINITE_TMS, SafariZoneGate_EventScript_IncenseClerkFinite
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SafariZoneGate_Pokemart_Incenses
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SafariZoneGate_Pokemart_Incenses:
	.2byte ITEM_SEA_INCENSE
	.2byte ITEM_LAX_INCENSE
	.2byte ITEM_NONE
	release
	end


SafariZoneGate_EventScript_IncenseClerkFinite::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SafariZoneGate_Pokemart_Incenses2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SafariZoneGate_Pokemart_Incenses2:
	.2byte ITEM_TM_HIDDEN_POWER
	.2byte ITEM_TM_SECRET_POWER
	.2byte ITEM_SEA_INCENSE
	.2byte ITEM_LAX_INCENSE
	.2byte ITEM_NONE
	release
	end

SafariZoneGate_EventScript_VitaminGuru::
	lock
	faceplayer
	message SafariZoneGate_Text_VitaminGuruSellWhatYouNeed
	waitmessage
	pokemart SafariZoneGate_Pokemart_VitaminGuru
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SafariZoneGate_Pokemart_VitaminGuru:
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CARBOS
	.2byte ITEM_ZINC
	.2byte ITEM_CALCIUM
	.2byte ITEM_HP_UP
	.2byte ITEM_NONE
	release
	end


SafariZoneGate_Text_VitaminGuruSellWhatYouNeed:
	.string "I'm the ENERGY GURU! I'll go for it and\n"
	.string "sell you what you need!$"


SafariZoneGate_EventScript_Pharmacy::
	lock
	msgbox SafariZoneGate_Text_PharmacySign, MSGBOX_SIGN
	closemessage
	release
	end

SafariZoneGate_Text_PharmacySign:
	.string "500 Years of Tradition\p"
	.string "SAFARI ZONE GATE PHARMACY\n"
	.string "(Formerly CIANWOOD CITY PHARMACY)\p"
	.string "We Await Your Medicinal Queries$"







SafariZoneGate_EventScript_Thorton::
	lock
	faceplayer
	playbgm MUS_HG_B_FACTORY, TRUE
	goto_if_eq VAR_THORTON_STATE, 1, SafariZoneGate_EventScript_ThortonState1
	goto_if_eq VAR_THORTON_STATE, 2, SafariZoneGate_EventScript_ThortonState2
	goto_if_eq VAR_THORTON_STATE, 3, SafariZoneGate_EventScript_ThortonState3
	goto_if_eq VAR_THORTON_STATE, 4, SafariZoneGate_EventScript_ThortonState4

SafariZoneGate_EventScript_ThortonState1::
	msgbox SafariZoneGate_Text_ChallengedByThorton, MSGBOX_DEFAULT
	multichoice 20, 6, MULTI_DAHLIACHALLENGE, FALSE 
	switch VAR_RESULT
	case 0, SafariZone_EventScript_ThortonNormal
	case 1, SafariZone_EventScript_ThortonHard
	case MULTI_B_PRESSED, SafariZone_EventScript_DeclineThortonChallenge
	goto SafariZone_EventScript_DeclineThortonChallenge

SafariZone_EventScript_ThortonNormal::
	msgbox SafariZone_Text_ThortonAreYouSureNormal, MSGBOX_DEFAULT
	multichoice 20, 6, MULTI_YESNO, FALSE
	switch VAR_RESULT
	case MULTI_B_PRESSED, SafariZone_EventScript_DeclineThortonChallenge
	case 0, SafariZone_EventScript_ThortonChooseNormalFight
	goto SafariZone_EventScript_DeclineThortonChallenge

SafariZone_EventScript_ThortonHard::
	msgbox SafariZone_Text_ThortonAreYouSureHard, MSGBOX_DEFAULT
	multichoice 20, 6, MULTI_YESNO, FALSE
	switch VAR_RESULT
	case MULTI_B_PRESSED, SafariZone_EventScript_DeclineThortonChallenge
	case 0, SafariZone_EventScript_ThortonChooseHardFight
	goto SafariZone_EventScript_DeclineThortonChallenge

SafariZone_EventScript_ThortonChooseNormalFight::
	random 3
	goto_if_eq VAR_RESULT, 1, SafariZone_EventScript_ThortonNormalVariantBChosen
	goto_if_eq VAR_RESULT, 2, SafariZone_EventScript_ThortonNormalVariantCChosen
	goto SafariZone_EventScript_ThortonNormalVariantAChosen

SafariZone_EventScript_ThortonNormalVariantAChosen::
	msgbox SafariZone_Text_ThortonRevealVariantA, MSGBOX_DEFAULT
	closemessage
	setvar VAR_THORTON_STATE, 2
	fadedefaultbgm
	release
	end

SafariZoneGate_EventScript_ThortonState2::
	msgbox SafariZone_Text_ThortonNormalChallengeVariantA, MSGBOX_DEFAULT
	multichoice 20, 6, MULTI_YESNO, FALSE
	switch VAR_RESULT
	case 0, SafariZone_EventScript_FightNormalVariantA
	case MULTI_B_PRESSED, SafariZone_EventScript_DeclineThortonChallenge
	goto SafariZone_EventScript_DeclineThortonChallenge

SafariZone_EventScript_FightNormalVariantA::
	msgbox SafariZone_Text_ThortonPreFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_CYNDAQUIL_1, SafariZoneGate_Text_ThortonWin
	playbgm MUS_HG_B_FACTORY, TRUE
	msgbox SafariZoneGate_Text_ThortonNormalAfter, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 2
	msgbox SafariZoneGate_Text_ThortonLeaving, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 19, SafariZoneGate_EventScript_ThortonLeave1
	call_if_eq VAR_TEMP_0, 20, SafariZoneGate_EventScript_ThortonLeave2
	waitmovement 0
	setflag FLAG_HIDE_SAFARIZONEGATE_THORTON
	removeobject LOCALID_SAFARIZONEGATE_THORTON
	fadedefaultbgm
	release
	end
	
SafariZone_EventScript_ThortonNormalVariantBChosen::
	msgbox SafariZone_Text_ThortonRevealVariantB, MSGBOX_DEFAULT
	closemessage
	setvar VAR_THORTON_STATE, 3
	fadedefaultbgm
	release
	end

SafariZoneGate_EventScript_ThortonState3::
	msgbox SafariZone_Text_ThortonNormalChallengeVariantB, MSGBOX_DEFAULT
	multichoice 20, 6, MULTI_YESNO, FALSE
	switch VAR_RESULT
	case MULTI_B_PRESSED, SafariZone_EventScript_DeclineThortonChallenge
	case 0, SafariZone_EventScript_FightNormalVariantB
	goto SafariZone_EventScript_DeclineThortonChallenge

SafariZone_EventScript_FightNormalVariantB::
	msgbox SafariZone_Text_ThortonPreFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_CHIKORITA_1, SafariZoneGate_Text_ThortonWin
	playbgm MUS_HG_B_FACTORY, TRUE
	msgbox SafariZoneGate_Text_ThortonNormalAfter, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 2
	msgbox SafariZoneGate_Text_ThortonLeaving, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 19, SafariZoneGate_EventScript_ThortonLeave1
	call_if_eq VAR_TEMP_0, 20, SafariZoneGate_EventScript_ThortonLeave2
	waitmovement 0
	setflag FLAG_HIDE_SAFARIZONEGATE_THORTON
	removeobject LOCALID_SAFARIZONEGATE_THORTON
	fadedefaultbgm
	release
	end

SafariZone_EventScript_ThortonNormalVariantCChosen::
	msgbox SafariZone_Text_ThortonRevealVariantC, MSGBOX_DEFAULT
	closemessage
	setvar VAR_THORTON_STATE, 4
	fadedefaultbgm
	release
	end

SafariZoneGate_EventScript_ThortonState4::
	msgbox SafariZone_Text_ThortonNormalChallengeVariantC, MSGBOX_DEFAULT
	multichoice 20, 6, MULTI_YESNO, FALSE
	switch VAR_RESULT
	case MULTI_B_PRESSED, SafariZone_EventScript_DeclineThortonChallenge
	case 0, SafariZone_EventScript_FightNormalVariantC
	goto SafariZone_EventScript_DeclineThortonChallenge

SafariZone_EventScript_FightNormalVariantC::
	msgbox SafariZone_Text_ThortonPreFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_TOTODILE_1, SafariZoneGate_Text_ThortonWin
	playbgm MUS_HG_B_FACTORY, TRUE
	msgbox SafariZoneGate_Text_ThortonNormalAfter, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 2
	msgbox SafariZoneGate_Text_ThortonLeaving, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 19, SafariZoneGate_EventScript_ThortonLeave1
	call_if_eq VAR_TEMP_0, 20, SafariZoneGate_EventScript_ThortonLeave2
	waitmovement 0
	setflag FLAG_HIDE_SAFARIZONEGATE_THORTON
	removeobject LOCALID_SAFARIZONEGATE_THORTON
	fadedefaultbgm
	release
	end




SafariZone_EventScript_ThortonChooseHardFight::
	random 3
	goto_if_eq VAR_RESULT, 1, SafariZone_EventScript_ThortonHardVariantBChosen
	goto_if_eq VAR_RESULT, 2, SafariZone_EventScript_ThortonHardVariantCChosen
	goto SafariZone_EventScript_ThortonHardVariantAChosen

SafariZone_EventScript_ThortonHardVariantAChosen::
	msgbox SafariZone_Text_ThortonPreFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_CYNDAQUIL_1, SafariZoneGate_Text_ThortonWin
	playbgm MUS_HG_B_FACTORY, TRUE
	msgbox SafariZoneGate_Text_ThortonHardAfter, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 4
	msgbox SafariZoneGate_Text_ThortonLeaving, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 19, SafariZoneGate_EventScript_ThortonLeave1
	call_if_eq VAR_TEMP_0, 20, SafariZoneGate_EventScript_ThortonLeave2
	waitmovement 0
	setflag FLAG_HIDE_SAFARIZONEGATE_THORTON
	removeobject LOCALID_SAFARIZONEGATE_THORTON
	fadedefaultbgm
	release
	end

SafariZone_EventScript_ThortonHardVariantBChosen::
	msgbox SafariZone_Text_ThortonPreFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_CHIKORITA_1, SafariZoneGate_Text_ThortonWin
	playbgm MUS_HG_B_FACTORY, TRUE
	msgbox SafariZoneGate_Text_ThortonHardAfter, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 4
	msgbox SafariZoneGate_Text_ThortonLeaving, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 19, SafariZoneGate_EventScript_ThortonLeave1
	call_if_eq VAR_TEMP_0, 20, SafariZoneGate_EventScript_ThortonLeave2
	waitmovement 0
	setflag FLAG_HIDE_SAFARIZONEGATE_THORTON
	removeobject LOCALID_SAFARIZONEGATE_THORTON
	fadedefaultbgm
	release
	end

SafariZone_EventScript_ThortonHardVariantCChosen::
	msgbox SafariZone_Text_ThortonPreFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_TOTODILE_1, SafariZoneGate_Text_ThortonWin
	playbgm MUS_HG_B_FACTORY, TRUE
	msgbox SafariZoneGate_Text_ThortonHardAfter, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 4
	msgbox SafariZoneGate_Text_ThortonLeaving, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 19, SafariZoneGate_EventScript_ThortonLeave1
	call_if_eq VAR_TEMP_0, 20, SafariZoneGate_EventScript_ThortonLeave2
	waitmovement 0
	setflag FLAG_HIDE_SAFARIZONEGATE_THORTON
	removeobject LOCALID_SAFARIZONEGATE_THORTON
	fadedefaultbgm
	release
	end


SafariZoneGate_EventScript_ThortonLeave1::
	applymovement LOCALID_SAFARIZONEGATE_THORTON, SafariZoneGate_Movement_ThortonLeave1
	waitmovement 0
	return

SafariZoneGate_EventScript_ThortonLeave2::
	applymovement LOCALID_SAFARIZONEGATE_THORTON, SafariZoneGate_Movement_ThortonLeave2
	waitmovement 0
	return

SafariZoneGate_Movement_ThortonLeave1:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

SafariZoneGate_Movement_ThortonLeave2:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

SafariZone_EventScript_DeclineThortonChallenge::
	msgbox SafariZone_Text_DeclineThortonChallenge, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	release
	end



SafariZoneGate_Text_ChallengedByThorton:
	.string "State1. Normal, Hard or Exit?$"

SafariZone_Text_ThortonAreYouSureNormal:
	.string "You want normal?$"

SafariZone_Text_ThortonAreYouSureHard:
	.string "You want hard?$"

SafariZone_Text_DeclineThortonChallenge:
	.string "OK, no fight.$"

SafariZone_Text_ThortonRevealVariantA:
	.string "You will fight VariantA Cynda.$"

SafariZone_Text_ThortonRevealVariantB:
	.string "You will fight VariantB Chiko.$"

SafariZone_Text_ThortonRevealVariantC:
	.string "You will fight VariantC Toto.$"

SafariZone_Text_ThortonNormalChallengeVariantA:
	.string "State2. Are you ready? Remember...\n"
	.string "You will fight VariantA Cynda.$"

SafariZone_Text_ThortonNormalChallengeVariantB:
	.string "State3. Are you ready? Remember...\n"
	.string "You will fight VariantB Chiko.$"

SafariZone_Text_ThortonNormalChallengeVariantC:
	.string "State4. Are you ready? Remember...\n"
	.string "You will fight VariantC Toto.$"

SafariZone_Text_ThortonPreFight:
	.string "Time to battle!$"

SafariZoneGate_Text_ThortonWin:
	.string "GG!$"

SafariZoneGate_Text_ThortonNormalAfter:
	.string "Here. 2x Potion reward.$"

SafariZoneGate_Text_ThortonHardAfter:
	.string "Here. 4x Potion reward.$"

SafariZoneGate_Text_ThortonLeaving:
	.string "I leave now.$"
