#pragma once

#include "Player.h"
#include "Card.h"

void display_hand(const Player& player);
int select_card(const Player& player);
void display_card(const Card& card);