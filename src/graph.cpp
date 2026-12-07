#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    if (adjacency_.find(vertex) != adjacency_.end()) {
        return false; // Vertex already exists
    }
    adjacency_[vertex] = {}; // Add vertex with empty neighbors
    return true;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        return false; // One or both vertices do not exist
    }
    adjacency_[from][to] = weight; // Add edge with weight
    return true;
}
    

bool Graph::removeVertex(const Vertex& vertex) {
    if (adjacency_.find(vertex) == adjacency_.end()) {
        return false; // Vertex does not exist
    }
    adjacency_.erase(vertex);
    // Remove any edges pointing to this vertex
    for (auto& [from, neighbors] : adjacency_) {
        neighbors.erase(vertex);
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        return false; // One or both vertices do not exist
    }
    if (adjacency_[from].find(to) == adjacency_[from].end()) {
        return false; // Edge does not exist
    }
    adjacency_[from].erase(to);
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        return false; // One or both vertices do not exist
    }
    return adjacency_.at(from).find(to) != adjacency_.at(from).end();
    
    
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
   
    if (adjacency_.find(vertex) == adjacency_.end()) {
        throw std::invalid_argument("Vertex does not exist");
    }
    std::vector<Vertex> result;
    for (const auto& [neighbor, _] : adjacency_.at(vertex)) {
        result.push_back(neighbor);
    }
    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        throw std::invalid_argument("One or both vertices do not exist");
    }
    if (adjacency_.at(from).find(to) == adjacency_.at(from).end()) {
        throw std::invalid_argument("Edge does not exist");
    }
    return adjacency_.at(from).at(to);
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    
    if (adjacency_.find(vertex) == adjacency_.end()) {
        throw std::invalid_argument("Vertex does not exist");
    }
    std::size_t count = 0;
    for (const auto& [from, neighbors] : adjacency_) {
        if (neighbors.find(vertex) != neighbors.end()) {
            ++count;
        }
    }
    return count;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    if (adjacency_.find(vertex) == adjacency_.end()) {
        throw std::invalid_argument("Vertex does not exist");
    }
    return adjacency_.at(vertex).size();
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    if (adjacency_.find(start) == adjacency_.end()) {
        throw std::invalid_argument("Start vertex does not exist");
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::queue<Vertex> queue;

    visited.insert(start);
    queue.push(start);

    while (!queue.empty()) {
        Vertex current = queue.front();
        queue.pop();
        result.push_back(current);

        for (const auto& [neighbor, _] : adjacency_.at(current)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                queue.push(neighbor);
            }
        }
    }

    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (adjacency_.find(start) == adjacency_.end()) {
        throw std::invalid_argument("Start vertex does not exist");
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::stack<Vertex> stack;

    visited.insert(start);
    stack.push(start);

    while (!stack.empty()) {
        Vertex current = stack.top();
        stack.pop();
        result.push_back(current);

        for (const auto& [neighbor, _] : adjacency_.at(current)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                stack.push(neighbor);
            }
        }
    }

    return result;
}


bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        throw std::invalid_argument("One or both vertices do not exist");
    }

    std::unordered_set<Vertex> visited;
    std::stack<Vertex> stack;
    stack.push(from);

    while (!stack.empty()) {
        Vertex current = stack.top();
        stack.pop();

        if (current == to) {
            return true; // Path found
        }

        if (visited.find(current) == visited.end()) {
            visited.insert(current);
            for (const auto& [neighbor, _] : adjacency_.at(current)) {
                stack.push(neighbor);
            }
        }
    }
    return false; // No path found
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        throw std::invalid_argument("One or both vertices do not exist");
    }
    
    std::unordered_map<Vertex, Vertex> predecessors;
    std::unordered_set<Vertex> visited;
    std::queue<Vertex> queue;

    visited.insert(from);
    queue.push(from);

    while (!queue.empty()) {
        Vertex current = queue.front();
        queue.pop();

        if (current == to) {
            // Reconstruct the path
            std::vector<Vertex> path;
            for (Vertex at = to; at != from; at = predecessors[at]) {
                path.push_back(at);
            }
            path.push_back(from);
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (const auto& [neighbor, _] : adjacency_.at(current)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                predecessors[neighbor] = current;
                queue.push(neighbor);
            }
        }
    }
    throw std::runtime_error("No path found");
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    
    if (adjacency_.empty()) {
        return {};
    }

    int index = 0;
    std::unordered_map<Vertex, int> indices;
    std::unordered_map<Vertex, int> lowlink;
    std::stack<Vertex> stack;

    std::unordered_set<Vertex> onStack;
    std::vector<std::vector<Vertex>> result;

    for (const auto& [vertex, _] : adjacency_) {
        if (indices.find(vertex) == indices.end()) {
            std::function<void(const Vertex&)> strongconnect = [&](const Vertex& v) {
                indices[v] = index;
                lowlink[v] = index;
                index++;
                stack.push(v);
                onStack.insert(v);

                for (const auto& [neighbor, _] : adjacency_.at(v)) {
                    if (indices.find(neighbor) == indices.end()) {
                        strongconnect(neighbor);
                        lowlink[v] = std::min(lowlink[v], lowlink[neighbor]);
                    } else if (onStack.find(neighbor) != onStack.end()) {
                        lowlink[v] = std::min(lowlink[v], indices[neighbor]);
                    }
                }

                if (lowlink[v] == indices[v]) {
                    std::vector<Vertex> component;
                    Vertex w;
                    do {
                        w = stack.top();
                        stack.pop();
                        onStack.erase(w);
                        component.push_back(w);
                    } while (w != v);
                    result.push_back(component);
                }
            };
            strongconnect(vertex);
        }
    }
    return result;
}
bool Graph::isStronglyConnected() const {
    
    if (adjacency_.empty()) {
        return true; // An empty graph is considered strongly connected
    }

    // Perform DFS from the first vertex
    const Vertex& start = adjacency_.begin()->first;
    std::unordered_set<Vertex> visited;
    std::stack<Vertex> stack;
    stack.push(start);

    while (!stack.empty()) {
        Vertex current = stack.top();
        stack.pop();
        visited.insert(current);

        for (const auto& [neighbor, _] : adjacency_.at(current)) {
            if (visited.find(neighbor) == visited.end()) {
                stack.push(neighbor);
            }
        }
    }

    // If not all vertices were visited, the graph is not strongly connected
    if (visited.size() != adjacency_.size()) {
        return false;
    }

    // Transpose the graph and perform DFS again
    Graph transposed = transpose();
    visited.clear();
    stack.push(start);

    while (!stack.empty()) {
        Vertex current = stack.top();
        stack.pop();
        visited.insert(current);

        for (const auto& [neighbor, _] : transposed.adjacency_.at(current)) {
            if (visited.find(neighbor) == visited.end()) {
                stack.push(neighbor);
            }
        }
    }

    // If not all vertices were visited in the transposed graph, it's not strongly connected
    return visited.size() == transposed.adjacency_.size();
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    std::vector<Graph::Vertex> result;
    visited[vertex] = true;
    result.push_back(vertex);
    return result;
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    for (const auto& [vertex, _] : adjacency_) {
        if (adjacency_.find(vertex) == adjacency_.end()) {
            throw std::invalid_argument("Vertex does not exist");
        }
    }
    std::unordered_map<Vertex, bool> visited;
    std::vector<Vertex> order;
    order.reserve(adjacency_.size());

    while (order.size() < adjacency_.size()) {
        for (const auto& [vertex, _] : adjacency_) {
            if (!visited[vertex]) {
                std::vector<Vertex> component = dfsVisit(vertex, visited);
                order.insert(order.end(), component.begin(), component.end());
            }
        }
    }
    return order;
}

Graph Graph::transpose() const {
    Graph transposed;
    for (const auto& [from, neighbors] : adjacency_) {
        transposed.addVertex(from);
        for (const auto& [to, weight] : neighbors) {
            transposed.addVertex(to);
            transposed.addEdge(to, from, weight); // Reverse the edge direction
        }
    }
    return transposed;
}
