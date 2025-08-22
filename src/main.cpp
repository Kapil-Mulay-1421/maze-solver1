#include <Arduino.h>
#include <vector>
#include <utility>
#include "mouse/Mouse.hpp"

void setup() {
    Serial.begin(115200);

    int mode = 0; // 0 = exploration, 1 = speedrun

    // Initialize a 16x16 maze with zeros
    std::vector<std::vector<int>> maze(16, std::vector<int>(16, 0));

    std::pair<int, int> start_point = {0, 0};
    std::pair<int, int> goal = {8, 8};

    // Create a Mouse object
    Mouse mouse(start_point.first, start_point.second, {}, goal, maze, {}, "right_first");
    if(mode == 0) {
        // First navigation to goal
        Serial.println("scanning walls");
        mouse.scanWalls();
        Serial.println("flood filling maze");
        maze = mouse.floodFill();
        Serial.println("navigating to goal");
        mouse.navigate(maze);

        // Navigate back to start
        mouse.setGoal(start_point);
        mouse.scanWalls();
        maze = mouse.floodFill();
        mouse.navigate(maze, true);

        // Navigate to goal again
        mouse.setGoal(goal);
        mouse.scanWalls();
        maze = mouse.floodFill();
        mouse.navigate(maze);

        // // Navigate back again to start
        // mouse.setGoal(start_point);
        // mouse.scanWalls();
        // maze = mouse.floodFill();
        // mouse.navigate(maze, true);

        // Print all found paths
        Serial.println("All paths found:");
        for (const auto& path : mouse.getKnownPaths()) {
            Serial.print("Path: ");
            for (auto& p : path.positions) {
                Serial.print("(");
                Serial.print(p.first);
                Serial.print(",");
                Serial.print(p.second);
                Serial.print(") ");
            }
            Serial.print("\nLength: ");
            Serial.print(path.optimizedLength);
            Serial.print(", Turns: ");
            Serial.print(path.optimizedTurns);
            Serial.print(", Feasibility Score: ");
            Serial.println(path.feasibilityScore);
        }

        // Get and print best path
        auto best_path = mouse.getBestPath();
        Serial.println("The best path is:");
        for (auto& p : best_path->positions) {
            Serial.print("(");
            Serial.print(p.first);
            Serial.print(",");
            Serial.print(p.second);
            Serial.print(") ");
        }
        Serial.print("\nLength: ");
        Serial.print(best_path->optimizedLength);
        Serial.print(", Turns: ");
        Serial.print(best_path->optimizedTurns);
        Serial.print(", Feasibility Score: ");
        Serial.println(best_path->feasibilityScore);
    }

    mode = 1;
    if (mode == 1) {
        mouse.run();
    }

}

void loop() {
    // Empty since everything runs once in setup()
}
