#include "navgraph.h"
#include "utility/math.h"
#include <cmath>
#include <limits>
#include "debug/debugDraw.h"
#include <queue>

namespace Navigation {
    std::array<NodeID, MAX_NODES> NavigationGraph::reverseBFS(NodeID rootNode)


    {
        std::array<NodeID, MAX_NODES> parent;
        std::queue<uint16_t> skipped{};


        for(uint16_t i = 0; i < MAX_NODES; i++)
        {
            parent[i] = INVALID_NODE;
        }

            // Edge Case
            parent[rootNode] = rootNode;
            skipped.push(rootNode);
        
        while(!skipped.empty()) {

            NodeID curNodeID = skipped.front();
            skipped.pop();

            for(NodeID neighbor : nodes[curNodeID].adj) {
                    if(neighbor == INVALID_NODE)
                    continue;

                    if(parent[neighbor] != INVALID_NODE)
                    continue;

                    parent[neighbor] = curNodeID;
                    skipped.push(neighbor);
            }
        }
        return parent;
    }

    std::pair<NodeID, float> NavigationGraph::nearestNodeToPos(fm_vec3_t pos)
    {
        if (nodeCount == 0) {
            return {INVALID_NODE, std::numeric_limits<float>::infinity()};
        }

        NodeID nearestNode = INVALID_NODE;
        float nearestDistSq = std::numeric_limits<float>::max();
        for (NodeID i = 0; i < nodeCount; ++i) {
            const float distSq = fm_vec3_distance2(&nodes[i].pos, &pos);
            if (distSq < nearestDistSq) {
                nearestDistSq = distSq;
                nearestNode = i;
            }
        }

        return {nearestNode, std::sqrt(nearestDistSq)};
    }




    std::pair<NodeID, float> NavigationGraph::nearestAccessibleNodeToPos(fm_vec3_t pos)
    {
        if (nodeCount == 0) {
            return {INVALID_NODE, std::numeric_limits<float>::infinity()};
        }

        NodeID nearestNode = INVALID_NODE;
        float nearestDistSq = std::numeric_limits<float>::max();
        for (NodeID i = 0; i < nodeCount; ++i) {
            const float distSq = fm_vec3_distance(&nodes[i].pos, &pos);
            if (distSq < nearestDistSq) {
                    //float dist = std::sqrt(distSq);
                // Line check
                fm_vec3_t dir = Math_Extended::DirectionBetweenVectors(pos + fm_vec3_t({0, 0, 0.5}), nodes[i].pos);
                P64::Coll::Raycast ray = P64::Coll::Raycast::create(nodes[i].pos, dir, distSq, P64::Coll::RaycastColliderTypeFlags::ALL, false, 0b01110111);
                P64::Debug::drawLine(
                nodes[i].pos,
                pos, RGBA32(255, 255, 255, 255)
                );
                P64::Coll::RaycastHit rayHit;
                P64::SceneManager::getCurrent().getCollision().raycast(ray, rayHit);

                if(!rayHit.didHit) {
                    nearestDistSq = distSq;
                    nearestNode = i;
                }
            }
        }

        return {nearestNode, sqrt(nearestDistSq)};
    }

    bool NavigationGraph::inNodeRadius(fm_vec3_t pos, NodeID nodeID)
    {

        fm_vec3_t nodePos = this->nodes[nodeID].pos;
        float nodeRad = this->nodes[nodeID].radius;

        float dist = fm_vec3_distance(&pos, &nodePos);

        if(dist <= nodeRad) {
            return true;
        }
        return false;
    }

    void NavigationGraph::JSONtoNavGraph(nlohmann::json json)
    {
        const auto& nodes = json.at("nodes");

        if(nodes.size() > MAX_NODES) {

            return;
        }

        for(size_t i = 0; i < nodes.size(); ++i) {
            const auto& node = nodes.at(i);
            const auto& pos = node.at("pos");
            
            this->nodes[i].pos = {
                pos.at("x").get<float>(),
                pos.at("y").get<float>(),
                pos.at("z").get<float>()
            };

            this->nodes[i].adj = node.at("adj").get<std::vector<uint16_t>>();
            this->nodes[i].adjCount = static_cast<uint16_t>(this->nodes[i].adj.size());
            this->nodes[i].radius = node.value("radius", 1.0f);

            debugf("NODE FOUND: %d\n", i);
        
        }

    this->nodeCount = static_cast<uint16_t>(nodes.size());
    }


}
