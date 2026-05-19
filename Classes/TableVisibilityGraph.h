#pragma once

#include <vector>
#include <queue>

class TableVisibilityGraph {
public:
	static const int MAX_CARDS = 128;
	static const int MAX_EDGES = 512;
       
    //重构整张图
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
    void add(int a, int b) {
        if (a < 0 || b < 0 || a >= _cardCount || b >= _cardCount) {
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
    
    //移除掉某张牌之后判断剩下的牌是否可见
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
    
    // 回退时恢复桌面牌
    // 为了避免局部恢复出错，直接重算入度
    void restoreCard(int cardIndex) {
        if (cardIndex < 0 || cardIndex >= _cardCount) {
            return;
        }
        //这里采用暴力扫图的方式进行度的恢复
        _active[cardIndex] = true;
        rebuildIndegree();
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
    int _h[MAX_CARDS];
    int _e[MAX_EDGES];
    int _ne[MAX_EDGES];
    int _indegree[MAX_CARDS];//结点入度
    bool _active[MAX_CARDS];
};