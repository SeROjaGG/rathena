// Copyright (c) rAthena Dev Teams - Licensed under GNU GPL
// For more information, see LICENCE in the main folder

/**
 * Custom Atcommands
 * Place the body of custom atcommands in this file.
 * Format:
 *	ACMD_FUNC(command_name)
 *	{
 *		<code>;
 *	}
 **/

//ACMD_FUNC(newcommand)
//{
//	clif_displaymessage(fd, "It works!");
//	clif_specialeffect(&sd->bl, EF_HEARTCASTING, AREA);
//	return 0;
//}

static std::vector<std::string> atcommand_split_names( const std::string& list ){
	std::vector<std::string> names;
	size_t start = 0;

	while( start < list.size() ){
		size_t end = list.find( ',', start );

		if( end == std::string::npos ){
			end = list.size();
		}
		if( end > start ){
			names.push_back( list.substr( start, end - start ) );
		}
		start = end + 1;
	}

	return names;
}

/**
 * Replaces every command a player group may use, for online players too.
 * This also ends an "all_commands" permission of the group, which would override the list.
 * @param group_id Player group
 * @param self Comma separated names usable as @command
 * @param others Comma separated names usable as #command
 * @return true if something changed
 */
bool atcommand_set_group( uint32 group_id, const std::string& self, const std::string& others ){
	std::shared_ptr<s_player_group> group = player_group_db.find( group_id );

	if( group == nullptr ){
		return false;
	}

	std::vector<std::string> commands = atcommand_split_names( self );
	std::vector<std::string> char_commands = atcommand_split_names( others );

	if( !group->has_permission( PC_PERM_USE_ALL_COMMANDS ) && group->commands == commands && group->char_commands == char_commands ){
		return false;
	}

	group->permissions.reset( PC_PERM_USE_ALL_COMMANDS );
	group->commands = commands;
	group->char_commands = char_commands;

	DBIterator* iter = db_iterator( atcommand_db );

	for( AtCommandInfo* cmd = (AtCommandInfo*)dbi_first( iter ); dbi_exists( iter ); cmd = (AtCommandInfo*)dbi_next( iter ) ){
		cmd->at_groups[group->index] = group->can_use_command( cmd->command, COMMAND_ATCOMMAND );
		cmd->char_groups[group->index] = group->can_use_command( cmd->command, COMMAND_CHARCOMMAND );
	}
	dbi_destroy( iter );

	struct s_mapiterator* players = mapit_getallusers();

	for( map_session_data* sd = (map_session_data*)mapit_first( players ); mapit_exists( players ); sd = (map_session_data*)mapit_next( players ) ){
		if( sd->group_id == group_id ){
			pc_group_pc_load( sd );
		}
	}
	mapit_free( players );

	return true;
}
