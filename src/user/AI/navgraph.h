#pragma once

#include "script/userScript.h"
#include "scene/sceneManager.h"
#include "nlohmann/json.hpp"

#include <map>
#include <vector>

#define INVALID_NODE 255
#define MAX_NODES 254
#define MAX_EDGES 1024

typedef uint16_t NodeID;

namespace Navigation {
    struct NavNode {
        fm_vec3_t pos;
        std::vector<uint16_t> adj;
        float radius = 1;
        uint16_t adjCount = 0;
    };

    struct NavEdge {
        uint16_t a;
        uint16_t b;
    };

    struct navPath {
        std::array<NodeID, MAX_NODES> path;
        NodeID rootNode = 0;
    };

    class NavigationGraph {
        public:
        NavNode nodes[MAX_NODES];
        NavEdge edges[MAX_EDGES];
        uint16_t nodeCount = 0;


        ///@brief cached list of all the node parent tables to get to different objects. (use this instead of running BFS everytime for different AI-piloted NPCs).
        /// key is the objectID, or identification of whatever is to be traced for.
        std::map<uint16_t, navPath> cachedPaths = {};
        /// @brief Computes the path from a node to every other node using a reverse Breadth-First-Search algorithm.
        /// @param rootNode The node to start the search at. (e.g. the player to be chased, the sigil to be corrupted)
        /// @return array of parented nodes. these can be reused and searched through as long as the path is still valid.
        std::array<NodeID, MAX_NODES> reverseBFS(NodeID rootNode);

        // Finds the nearest node given a position in world space.
        std::pair<NodeID, float> nearestNodeToPos(fm_vec3_t pos);


        // Finds the nearest node while also performing trace checks to ensure nothing is blocking it physically.
        std::pair<NodeID, float> nearestAccessibleNodeToPos(fm_vec3_t pos);

        bool inNodeRadius(fm_vec3_t pos, NodeID nodeID);

        void JSONtoNavGraph(nlohmann::json json);
    };
}