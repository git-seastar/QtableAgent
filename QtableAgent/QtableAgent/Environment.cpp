#include "Environment.h"
#include <iostream>
#include <stdexcept>

// 0:UP, 1:DOWN, 2:LEFT, 3:RIGHT

/*
 * [Environment 생성자 구현]
 */
Environment::Environment(int width, int height)
    : m_width(width), m_height(height) // 멤버 변수 초기화
{
    // 1. 2D 벡터인 m_grid의 크기를 (height x width)로 설정하고,
    //    모든 칸을 'EMPTY'로 초기화
    m_grid.resize(m_height, std::vector<TileType>(m_width, TileType::EMPTY));

    // 2. 맵을 하드코딩으로 그립니다.
    //    (0,0)은 왼쪽 위입니다. m_grid[y][x]
    m_start_state = { 0, 0 };
    m_grid[0][0] = TileType::START;

    m_grid[1][1] = TileType::WALL;
    m_grid[1][3] = TileType::WALL;
    m_grid[3][1] = TileType::WALL;
    m_grid[4][3] = TileType::WALL;

    m_grid[4][4] = TileType::GOAL;
}

/*
 * [reset 구현]
 * 에피소드가 새로 시작될 때마다 호출됨
 */
State Environment::reset() {
    // 에이전트를 항상 시작 지점(0, 0)으로 돌려보냄
    return m_start_state;
}

/*
 * [step 구현]
 * "에이전트가 'current_state'에서 'action'을 했을 때,
 * '무슨 일이 일어나는지' 계산하고 결과를 알려주는" 함수
 *
 * (next_state, reward, done은 '참조(&)'로 전달되었으므로,
 * 여기서 값을 바꾸면 main.cpp의 변수 값이 '직접' 바뀝니다)
 */
void Environment::step(int action, State& next_state, double& reward, bool& done, const State& current_state) {

    // 1. 현재 위치(x, y)를 가져옴
    int x = current_state.x;
    int y = current_state.y;

    // 2. 행동(action)에 따라 다음 위치(x, y)를 '시도'
    if (action == 0) y--; // UP (y좌표 감소)
    else if (action == 1) y++; // DOWN (y좌표 증가)
    else if (action == 2) x--; // LEFT (x좌표 감소)
    else if (action == 3) x++; // RIGHT (x좌표 증가)

    // 3. 맵 경계 체크 (벽에 부딪힌 것과 동일)
    //    x가 0보다 작거나, x가 맵 너비(5)보다 크거나 같거나, ...
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
        next_state = current_state; // [결과1] 다음 상태 = 현재 상태 (이동 실패)
        reward = -10.0;             // [결과2] 보상 = -10점 (강한 페널티)
        done = false;               // [결과3] 에피소드 종료 = 아님
        return; // 함수 종료
    }

    // 4. (경계 안이라면) 다음 칸의 타일 종류 확인
    TileType tile = m_grid[y][x];

    if (tile == TileType::WALL) {
        // 벽에 부딪혔을 때
        next_state = current_state; // [결과1] 다음 상태 = 현재 상태 (이동 실패)
        reward = -10.0;             // [결과2] 보상 = -10점 (강한 페널티)
        done = false;               // [결과3] 에피소드 종료 = 아님
    }
    else if (tile == TileType::GOAL) {
        // "목표 지점"에 도착했을 때
        next_state = { x, y };        // [결과1] 다음 상태 = 새 위치 (이동 성공)
        reward = 100.0;             // [결과2] 보상 = +100점 (엄청난 보상!)
        done = true;                // [결과3] 에피소드 종료 = '성공' (루프 멈춤)
    }
    else { // EMPTY 또는 START 타일일 때
        // "그냥 길"을 밟았을 때
        next_state = { x, y };        // [결과1] 다음 상태 = 새 위치 (이동 성공)
        reward = -1.0;              // [결과2] 보상 = -1점 (이동 페널티)
        // (AI가 '최단 경로'를 찾도록 유도.
        //  가만히 있는 것보다 -1점을 받는 게 낫고,
        //  빙빙 도는 것보다 -1점을 덜 받는 게 낫다)
        done = false;               // [결과3] 에피소드 종료 = 아님
    }
}

/*
 * [print 구현]
 * (콘솔 시각화용)
 */
void Environment::print(const State& agent_state) const {
    system("cls"); // 콘솔 창 깨끗하게 지우기 (Windows 전용)

    // 맵의 모든 Y좌표를 순회
    for (int y = 0; y < m_height; ++y) {
        // 맵의 모든 X좌표를 순회
        for (int x = 0; x < m_width; ++x) {

            // 만약 현재 그릴 칸이 에이전트의 위치라면
            if (agent_state.x == x && agent_state.y == y) {
                std::cout << "A "; // 에이전트 'A' 출력
            }
            else {
                // 아니라면, 맵 타일 종류에 따라 출력
                TileType tile = m_grid[y][x];
                if (tile == TileType::START) std::cout << "S ";
                else if (tile == TileType::GOAL) std::cout << "G ";
                else if (tile == TileType::WALL) std::cout << "W ";
                else std::cout << ". ";
            }
        }
        std::cout << std::endl; // 한 줄 그리기 끝나면 줄바꿈
    }
}