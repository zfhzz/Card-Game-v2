#pragma once

#include <vector>
#include <queue>

// 桌面牌可见性图。
// 约定：add(a, b) 表示 a 盖住 b。
// 因此，某张牌的入度 indegree[x] 表示当前有几张牌压着它。
// indegree[x] == 0 的桌面牌，就是当前可见、可点击的牌。
class TableVisibilityGraph {
public:
    static const int MAX_CARDS = 128;
    static const int MAX_EDGES = 512;

    // 重置整张图。
    void reset(int cardCount) {
        _cardCount = cardCount;
        _edgeCount = 0;

        for (int i = 0; i < MAX_CARDS; ++i) {
            _h[i] = -1;
            _indegree[i] = 0;
            _active[i] = false;
        }

        for (int i = 0; i < cardCount; ++i) {
            _active[i] = true;
        }
    }

    // 加边：a 盖住 b。
    // 这是链式前向星写法：e[pos] 存终点，ne[pos] 串起同起点的上一条边。
    void add(int a, int b) {
        if (a < 0 || b < 0 || a >= _cardCount || b >= _cardCount) {
            return;
        }

        if (_edgeCount >= MAX_EDGES) {
            return;
        }

        _e[_edgeCount] = b;
        _ne[_edgeCount] = _h[a];
        _h[a] = _edgeCount++;

        if (_active[a] && _active[b]) {
            _indegree[b]++;
        }
    }

    // 判断某张桌面牌是否可见。
    bool isVisible(int cardIndex) const {
        if (cardIndex < 0 || cardIndex >= _cardCount) {
            return false;
        }

        return _active[cardIndex] && _indegree[cardIndex] == 0;
    }

    // 桌面牌被移走后，从图里移除。
    // 它盖住的牌入度会减少，后面的牌可能因此露出来。
    bool removeCard(int cardIndex) {
        if (!isVisible(cardIndex)) {
            return false;
        }

        _active[cardIndex] = false;

        for (int edge = _h[cardIndex]; edge != -1; edge = _ne[edge]) {
            int coveredCard = _e[edge];

            if (_active[coveredCard]) {
                _indegree[coveredCard]--;
            }
        }

        return true;
    }

    // 回退时恢复桌面牌。
    // 这里直接重算入度，代码更稳，也更容易维护。
    void restoreCard(int cardIndex) {
        if (cardIndex < 0 || cardIndex >= _cardCount) {
            return;
        }

        _active[cardIndex] = true;
        rebuildIndegree();
    }

    // 拓扑排序结果可以理解为当前桌面牌逐步露出的顺序。
    std::vector<int> topologicalSort() const {
        std::vector<int> result;
        std::queue<int> q;

        int degree[MAX_CARDS];
        for (int i = 0; i < _cardCount; ++i) {
            degree[i] = _indegree[i];

            if (_active[i] && degree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            result.push_back(current);

            for (int edge = _h[current]; edge != -1; edge = _ne[edge]) {
                int next = _e[edge];

                if (!_active[next]) {
                    continue;
                }

                degree[next]--;

                if (degree[next] == 0) {
                    q.push(next);
                }
            }
        }

        return result;
    }

private:
    void rebuildIndegree() {
        for (int i = 0; i < _cardCount; ++i) {
            _indegree[i] = 0;
        }

        for (int a = 0; a < _cardCount; ++a) {
            if (!_active[a]) {
                continue;
            }

            for (int edge = _h[a]; edge != -1; edge = _ne[edge]) {
                int b = _e[edge];

                if (_active[b]) {
                    _indegree[b]++;
                }
            }
        }
    }

private:
    int _cardCount = 0;
    int _edgeCount = 0;

    int _h[MAX_CARDS];        // 每张牌的第一条出边
    int _e[MAX_EDGES];        // 边的终点
    int _ne[MAX_EDGES];       // 同起点的下一条边
    int _indegree[MAX_CARDS]; // 当前有几张牌压着它
    bool _active[MAX_CARDS];  // 这张桌面牌是否仍在桌面区
};
