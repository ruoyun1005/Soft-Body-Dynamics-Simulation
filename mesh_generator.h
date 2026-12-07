#pragma once
#include<iostream>
#include<vector>
#include <array>
#include<glm/vec3.hpp>
#include <algorithm>
#include <utility>
#include <map>

using namespace std;
using namespace glm;

float phi = (1.0f + sqrt(5.0f)) / 2.0f;
float r = sqrt(1.0f + phi * phi); 

vector<pair<int, int>> edges_id;
map<pair<int, int>, int> midpoint_cache;


vector<vec3> vertices = {
    {-1,  phi, 0}, { 1,  phi, 0}, {-1, -phi, 0}, { 1, -phi, 0},
    { 0, -1,  phi}, { 0,  1,  phi}, { 0, -1, -phi}, { 0,  1, -phi},
    { phi, 0, -1}, { phi, 0,  1}, {-phi, 0, -1}, {-phi, 0,  1}
};

// 每個面的頂點索引
vector<std::array<int,3>> faces = {
    {0,11,5}, {0,5,1}, {0,1,7}, {0,7,10}, {0,10,11},
    {1,5,9}, {5,11,4}, {11,10,2}, {10,7,6}, {7,1,8},
    {3,9,4}, {3,4,2}, {3,2,6}, {3,6,8}, {3,8,9},
    {4,9,5}, {2,4,11}, {6,2,10}, {8,6,7}, {9,8,1}
};

int get_midpoint(int a, int b, map<pair<int, int>, int>& cache, float r){
    pair<int, int> key = {std::min(a,b), std::max(a,b)};

    auto it = cache.find(key);
    if(it !=cache.end()){
        return it->second;
    }
    else{
        vec3 pt_a = vertices[a];
        vec3 pt_b = vertices[b];

        vec3 pt_d =normalize((pt_a + pt_b)/2.0f)*r;
        vertices.push_back(pt_d);
        int index = vertices.size() - 1;
        cache[key] = index;
        
        return index;
    }
}

//要把每一個面再細分成四個三角面
void seperate_mesh(){
    vector<std::array<int,3>> new_faces;
    for (auto&face : faces){
        int a = face[0];
        int b = face[1];
        int c = face[2];

        int d = get_midpoint(a, b, midpoint_cache, r);
        int e = get_midpoint(a, c, midpoint_cache, r);
        int f = get_midpoint(b, c, midpoint_cache, r);
        
        new_faces.push_back({a,d,e});
        new_faces.push_back({d,b,f});
        new_faces.push_back({e,f,c});
        new_faces.push_back({d,f,e});
    }
    faces = new_faces;
}



void mesh_generator(){
    for (auto&face : faces){

        pair<int, int> e1 = {face[0], face[1]};
        pair<int, int> e2 = {face[1], face[2]};
        pair<int, int> e3 = {face[0], face[2]};

        if (e1.first > e1.second) swap(e1.first, e1.second);
        if(find(edges_id.begin(), edges_id.end(), e1) == edges_id.end()){
            edges_id.push_back(e1);
        };

        if (e2.first > e2.second) swap(e2.first, e2.second);
        if(find(edges_id.begin(), edges_id.end(), e2) == edges_id.end()){
            edges_id.push_back(e2);
        };
        if (e3.first > e3.second) swap(e3.first, e3.second);
        if(find(edges_id.begin(), edges_id.end(), e3) == edges_id.end()){
            edges_id.push_back(e3);
        };       
    } //cout << edges_list << endl;
}

void build_icosphere(int subdiv){
    for (int i = 0; i < subdiv; i++) {
        seperate_mesh();
    }

    mesh_generator();

    cout << "V = " << vertices.size()
         << ", E = " << edges_id.size()
         << ", F = " << faces.size() << endl;
}
