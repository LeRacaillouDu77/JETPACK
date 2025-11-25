/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** test_player_info.cpp
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../include/server.hpp"

Test(PlayerInfo, test_constructor) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    cr_assert_eq(player.getY(), 100.0f, "Y position should be initialized to 100.0f");
    cr_assert_eq(player.getWidth(), 30.0f, "Width should be initialized to 30.0f");
    cr_assert_eq(player.getHeight(), 40.0f, "Height should be initialized to 40.0f");
    cr_assert_eq(player.getVelocity(), 0.0f, "Velocity should be initialized to 0.0f");
    cr_assert_eq(player.isJetpackActive(), false, "Jetpack should be inactive by default");
}

Test(PlayerInfo, test_setters_getters) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    player.setY(200.0f);
    cr_assert_eq(player.getY(), 200.0f, "Y position should be updated to 200.0f");
    player.setVelocity(5.0f);
    cr_assert_eq(player.getVelocity(), 5.0f, "Velocity should be updated to 5.0f");
    player.setJetpackActive(true);
    cr_assert_eq(player.isJetpackActive(), true, "Jetpack should be active");
    player.setAlive(false);
    cr_assert_eq(player.isAlive(), false, "Player should be dead");
    player.setScore(100);
    cr_assert_eq(player.getScore(), 100, "Score should be 100");
}

Test(PlayerInfo, test_initial_score) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    cr_assert_eq(player.getScore(), 0, "Initial score should be 0");
}

Test(PlayerInfo, test_multiple_score_updates) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    player.setScore(10);
    cr_assert_eq(player.getScore(), 10, "Score should be 10 after first update");
    player.setScore(20);
    cr_assert_eq(player.getScore(), 20, "Score should be 20 after second update");
    player.setScore(0);
    cr_assert_eq(player.getScore(), 0, "Score should be 0 after reset");
}

Test(PlayerInfo, test_negative_position) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    player.setY(-50.0f);
    cr_assert_eq(player.getY(), -50.0f, "Y position should handle negative values");
}

Test(PlayerInfo, test_large_values) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    player.setY(99999.0f);
    cr_assert_eq(player.getY(), 99999.0f, "Y position should handle large values");
    player.setVelocity(9999.0f);
    cr_assert_eq(player.getVelocity(), 9999.0f, "Velocity should handle large values");
}

Test(PlayerInfo, test_toggle_jetpack) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    player.setJetpackActive(true);
    cr_assert_eq(player.isJetpackActive(), true, "Jetpack should be active");
    player.setJetpackActive(false);
    cr_assert_eq(player.isJetpackActive(), false, "Jetpack should be inactive");
    player.setJetpackActive(true);
    cr_assert_eq(player.isJetpackActive(), true, "Jetpack should be active again");
}

Test(PlayerInfo, test_alive_status) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    cr_assert_eq(player.isAlive(), true, "Player should be alive by default");
    player.setAlive(false);
    cr_assert_eq(player.isAlive(), false, "Player should be dead after setAlive(false)");
    player.setAlive(true);
    cr_assert_eq(player.isAlive(), true, "Player should be alive after setAlive(true)");
}

Test(PlayerInfo, test_zero_dimensions) {
    PlayerInfo player(100.0f, 0.0f, 0.0f);
    cr_assert_eq(player.getWidth(), 0.0f, "Width should be 0.0f");
    cr_assert_eq(player.getHeight(), 0.0f, "Height should be 0.0f");
}

Test(PlayerInfo, test_negative_velocity) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    player.setVelocity(-10.0f);
    cr_assert_eq(player.getVelocity(), -10.0f, "Velocity should handle negative values");
}

Test(PlayerInfo, test_decimal_precision) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    player.setY(100.123456f);
    cr_assert_float_eq(player.getY(), 100.123456f, 0.000001, "Y position should maintain decimal precision");
    player.setVelocity(5.987654f);
    cr_assert_float_eq(player.getVelocity(), 5.987654f, 0.000001, "Velocity should maintain decimal precision");
}

Test(PlayerInfo, test_sequential_updates) {
    PlayerInfo player(100.0f, 30.0f, 40.0f);
    player.setVelocity(5.0f);
    player.setY(player.getY() + player.getVelocity());
    cr_assert_eq(player.getY(), 105.0f, "Position should be updated correctly after first velocity addition");
    player.setVelocity(10.0f);
    player.setY(player.getY() + player.getVelocity());
    cr_assert_eq(player.getY(), 115.0f, "Position should be updated correctly after second velocity addition");
}