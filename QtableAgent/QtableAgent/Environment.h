#pragma once
#include <vector>

// (x, y) 좌표
struct State {
    int x, y;
};

// 맵 타일
enum class TileType { EMPTY, WALL, GOAL, START };

class Environment {
public:
    Environment(int width, int height);
    State reset();
    // [out] 파라미터로 결과를 반환
    void step(int action, State& next_state, double& reward, bool& done, const State& current_state);
    void print(const State& agent_state) const;
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
    int getNumActions() const { return 4; }

private:
    int m_width;
    int m_height;
    State m_start_state;
    std::vector<std::vector<TileType>> m_grid;
};