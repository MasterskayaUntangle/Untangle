#include "graph.h"
#include "common/math/geometry.h"

#include <algorithm>
namespace{
std::uint64_t makeIntersectionPair(std::uint32_t firstEdgeId,
                                   std::uint32_t seocndEdgeId){
    std::uint64_t minId = std::min(firstEdgeId, seocndEdgeId);
    std::uint64_t maxId = std::max(firstEdgeId, seocndEdgeId);
    return  (minId << 32) | maxId;
}


}
namespace common::game{

void Graph::addNode(Node node){
    if ( id_node_to_index_.contains(node.id) ){
        return;
    }
    id_node_to_index_.insert(std::make_pair(node.id, nodes_.size()));
    nodes_.push_back(node);
}

void Graph::addEdge(Edge edge){
    if ( !id_node_to_index_.contains(edge.from_node_id) ||
        !id_node_to_index_.contains(edge.to_node_id) )
    {
        return;
    }
    else if ( edge.from_node_id == edge.to_node_id ){
        return;
    }
    node_to_edges_[edge.from_node_id].push_back(edges_.size());
    node_to_edges_[edge.to_node_id].push_back(edges_.size());
    edges_.push_back(edge);
    const int count_intersection = 0;
    edge_intersection_counts_.push_back(count_intersection);
}

Node *Graph::getNode(std::uint32_t node_id){
    if ( id_node_to_index_.contains(node_id) ){
        const int index = id_node_to_index_[node_id];
        return &nodes_[index];
    }
    else{
        return nullptr;
    }
}

bool Graph::moveNode(std::uint32_t node_id, math::Point2D new_pos){
    if ( !id_node_to_index_.contains(node_id)){
        return false;
    }
    else{
        const int index = id_node_to_index_[node_id];
        nodes_[index].position = new_pos;
        return true;
    }
}

std::optional<std::uint32_t> Graph::findNodeAt(math::Point2D pos){
    auto finded = std::find_if(nodes_.begin(), nodes_.end(),[pos](const Node& node){
        return common::math::Geometry::isPointInCircle(pos, node.position, node.radius);
    });
    if (finded != nodes_.end() ){
        return finded->id;
    }
    else{
        return std::nullopt;
    }
}

std::size_t Graph::recalculateForNode(std::uint32_t moved_node_id){

}


}
