// Copyright (c) rAthena Dev Teams - Licensed under GNU GPL
// For more information, see LICENCE in the main folder

/**
 * Custom Script Commands
 * Place the body of custom script commands in this file.
 * Format:
 *	BUILDIN_FUNC(command_name)
 *	{
 *		<code>;
 *	}
 **/

//BUILDIN_FUNC(example)
//{
//	ShowInfo("buildin_example: It works!\n");
//	script_pushint(st,1);
//	return 0;
//}

bool atcommand_set_group( uint32 group_id, const std::string& self, const std::string& others );

/// setgroupcommands(<group id>,"<@commands>","<#commands>")
/// Replaces the commands of a player group. Names are separated by commas.
/// Returns 1 if that changed anything.
BUILDIN_FUNC(setgroupcommands)
{
	script_pushint( st, atcommand_set_group( script_getnum( st, 2 ), script_getstr( st, 3 ), script_getstr( st, 4 ) ) );
	return SCRIPT_CMD_SUCCESS;
}
