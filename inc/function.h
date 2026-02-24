#ifndef _FUNCTION_H
#define _FUNCTION_H

#define INITIAL_COST -1

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <queue>
#include <chrono>
#include "container.h"

struct CompareGCell{
    double alpha, beta, gamma, par_for_h;

    CompareGCell(double a, double b, double g, double p) 
        : alpha(a), beta(b), gamma(g), par_for_h(p) {}

    bool operator()(const GCell* a, const GCell* b) const {
        double cost_a = beta * a->of_cost + gamma * a->g_cost + alpha * (a->wire_length) + par_for_h * a->h_cost;
        double cost_b = beta * b->of_cost + gamma * b->g_cost + alpha * (b->wire_length) + par_for_h * b->h_cost;

        if(cost_a != cost_b){
            return cost_a > cost_b;
        }

        return a->h_cost > b->h_cost;

    }

};

void readInput(std::ifstream &gmp_input, std::ifstream &gcl_input, std::ifstream &cst_input, GridMap &grid_map, std::vector<std::vector<GCell>> &gcell_vec);
void initialRoute(Point &source, Point &target, std::vector<std::vector<GCell>> &gcell_vec, GridMap &grid_map, std::vector<Point> &routing_path);
void aStarRoute(Point &source, Point &target, std::vector<std::vector<GCell>> &gcell_vec, GridMap &grid_map, std::vector<Point> &routing_path);
void outputDrawLg(std::ofstream &draw_output, GridMap &grid_map, std::vector<std::vector<Point>> &routing_paths);
void outputResult(std::ofstream &lg_output, std::vector<std::vector<Point>> &routing_paths, GridMap &grid_map);
void insertCell(std::vector<GCell*> &open_list, GCell *cell_now, double &alpha, double &beta, double &gamma, double &delta);
void eraseCell(std::vector<GCell*> &open_list, GCell *cell_now);

#endif