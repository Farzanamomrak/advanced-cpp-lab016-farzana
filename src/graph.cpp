#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>
#include <unordered_map>
#include <functional>
#include <limits>

Graph::Graph() = default;

bool Graph::empty() const noexcept
{
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept
{
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept
{
    std::size_t count = 0;
    for (const auto &[vertex, neighbors] : adjacency_)
    {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex &vertex)
{
    auto result = adjacency_.emplace(vertex, std::unordered_map<Vertex, int>{});

    return result.second;
}

bool Graph::addEdge(const Vertex &from, const Vertex &to, int weight)
{
    if (weight <= 0)
    {
        throw std::invalid_argument("Weight must be positive");
    }
    addVertex(from);
    addVertex(to);

    auto &neighbors = adjacency_.at(from);
    if (neighbors.find(to) != neighbors.end())
    {
        return false;
    }
    neighbors[to] = weight;
    return true;
}

bool Graph::removeVertex(const Vertex &vertex)
{
    if (!containsVertex(vertex))
    {
        return false;
    }
    adjacency_.erase(vertex);
    // remove every incoming edge pointintg to the vertex
    for (auto &[from, neighbors] : adjacency_)
    {
        neighbors.erase(vertex);
    }
    return true;
}

bool Graph::removeEdge(const Vertex &from, const Vertex &to)
{
    if (!containsEdge(from, to))
    {
        return false;
    }
    adjacency_.at(from).erase(to);
    return true;
}

bool Graph::containsVertex(const Vertex &vertex) const
{
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex &from, const Vertex &to) const
{
    if (!containsVertex(from))
    {
        return false;
    }
    const auto &neighbors = adjacency_.at(from);
    return neighbors.find(to) != neighbors.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex &vertex) const
{
    if (!containsVertex(vertex))
    {
        throw std::out_of_range("Vertex not found");
    }

    std::vector<Vertex> result;
    for (const auto &[neighbor, edge_weight] : adjacency_.at(vertex))
    {
        result.push_back(neighbor);
    }
    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex &from, const Vertex &to) const
{
    if (!containsEdge(from, to))
    {
        return 0;
    }
    return adjacency_.at(from).at(to);
}

std::size_t Graph::inDegree(const Vertex &vertex) const
{
    if (!containsVertex(vertex))
    {
        return 0;
    }
    std::size_t count = 0;
    for (const auto &[from, neighbors] : adjacency_)
    {
        if (neighbors.find(vertex) != neighbors.end())
        {
            count++;
        }
    }
    return count;
}

std::size_t Graph::outDegree(const Vertex &vertex) const
{
    if (!containsVertex(vertex))
    {
        return 0;
    }
    return adjacency_.at(vertex).size();
}

std::vector<Graph::Vertex> Graph::vertices() const
{
    std::vector<Vertex> result;
    for (const auto &[vertex, _] : adjacency_)
    {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const
{
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto &[from, neighbors] : adjacency_)
    {
        for (const auto &[to, _] : neighbors)
        {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex &start) const
{
    std::vector<Vertex> result;
    if (!containsVertex(start))
    {
        return result;
    }
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;

    q.push(start);
    visited.insert(start);
    while (!q.empty())
    {
        Vertex current = q.front();
        q.pop();
        result.push_back(current);
        for (const auto &[neighbor, edge_weight] : adjacency_.at(current))
        {
            if (visited.insert(neighbor).second)
            {
                q.push(neighbor);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex &start) const
{
    std::vector<Vertex> result;
    if (!containsVertex(start))
    {
        return result;
    }
    std::stack<Vertex> s;
    std::unordered_set<Vertex> visited;
    s.push(start);
    while (!s.empty())
    {
        Vertex current = s.top();
        s.pop();
        if (visited.find(current) != visited.end())
        {
            continue;
        }
        visited.insert(current);
        result.push_back(current);
        for (const auto &[neighbor, edge_weight] : adjacency_.at(current))
        {
            if (visited.find(neighbor) == visited.end())
            {
                s.push(neighbor);
            }
        }
    }
    return result;
}

bool Graph::hasPath(const Vertex &from, const Vertex &to) const
{
    if (!containsVertex(from) || !containsVertex(to))
    {
        return false;
    }
    if (from == to)
    {
        return true;
    }
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;
    q.push(from);
    visited.insert(from);
    while (!q.empty())
    {
        Vertex current = q.front();
        q.pop();
        for (const auto &[neighbor, edge_weight] : adjacency_.at(current))
        {
            if (neighbor == to)
            {
                return true;
            }
            if (visited.insert(neighbor).second)
            {
                q.push(neighbor);
            }
        }
    }
    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex &from, const Vertex &to) const
{
    if (!containsVertex(from) || !containsVertex(to))
    {
        return {};
    }
    if (from == to)
    {
        return {from};
    }
    using Distance = long long;
    const Distance INF = std::numeric_limits<Distance>::max();
    std::unordered_map<Vertex, Distance> distances;
    std::unordered_map<Vertex, Vertex> previous;
    for (const auto &vertex : vertices())
    {
        distances[vertex] = INF;
    }
    using Entry = std::pair<Distance, Vertex>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pq;
    distances[from] = 0;
    pq.emplace(0, from);

    while (!pq.empty())
    {
        auto [current_distance, current_vertex] = pq.top();
        pq.pop();
        if (current_distance != distances[current_vertex])
        {
            continue;
        }
        if (current_vertex == to)
        {
            break;
        }
        for (const auto &[neighbor, edge_weight] : adjacency_.at(current_vertex))
        {
            Distance new_distance = current_distance + edge_weight;
            if (new_distance < distances[neighbor])
            {
                distances[neighbor] = new_distance;
                previous[neighbor] = current_vertex;
                pq.push({new_distance, neighbor});
            }
        }
    }
    if (distances[to] == INF)
    {
        return {};
    }
    std::vector<Vertex> path;
    Vertex current = to;
    while (current != from)
    {
        path.push_back(current);
        current = previous.at(current);
    }
    path.push_back(from);
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const
{
    std::vector<std::vector<Vertex>> components;
    if (empty())
    {
        return components;
    }
    // first dfs to get finishing order
    std::vector<Vertex> order = topologicalOrder();
    // reverse all directed edges
    Graph reversed = transpose();
    // reset visited information
    std::unordered_map<Vertex, bool> visited;
    for (const auto &vertex : vertices())
    {
        visited[vertex] = false;
    }
    // second dfs in the order of finishing times
    for (auto it = order.rbegin(); it != order.rend(); ++it)
    {
        if (!visited[*it])
        {
            auto component = reversed.dfsVisit(*it, visited);
            std::sort(component.begin(), component.end());
            components.push_back(component);
        }
    }
    //
    std::sort(components.begin(), components.end());
    return components;
}

bool Graph::isStronglyConnected() const
{
    return stronglyConnectedComponents().size() <= 1;
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex &vertex, std::unordered_map<Vertex, bool> &visited) const
{
    std::vector<Vertex> result;
    visited[vertex] = true;

    for (const auto &[neighbor, edge_weight] : adjacency_.at(vertex))
    {
        if (!visited[neighbor])
        {
            auto childResult = dfsVisit(neighbor, visited);
            result.insert(result.end(), childResult.begin(), childResult.end());
        }
    }
    result.push_back(vertex);
    return result;
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const
{
    std::vector<Vertex> order;
    std::unordered_map<Vertex, bool> visited;
    for (const auto &vertex : vertices())
    {
        visited[vertex] = false;
    }
    for (const auto &vertex : vertices())
    {
        if (!visited[vertex])
        {
            auto result = dfsVisit(vertex, visited);
            order.insert(order.end(), result.begin(), result.end());
        }
    }
    return order;
}

Graph Graph::transpose() const
{
    Graph reversed;
    for (const auto &vertex : vertices())
    {
        reversed.addVertex(vertex);
    }
    for (const auto &[from, neighbors] : adjacency_)
    {
        for (const auto &[to, edgeWeight] : neighbors)
        {
            reversed.addEdge(to, from, edgeWeight);
        }
    }
    return reversed;
}
