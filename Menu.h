#pragma once
#include <string>
#include "Song.h"
#include "User.h"

void showMainMenu();
void showUserMenu();
void signIn(const std::vector<User>& usuarios);
void registers();
void createPlaylist();
void addSongPlaylist();
void showPlaylist();
