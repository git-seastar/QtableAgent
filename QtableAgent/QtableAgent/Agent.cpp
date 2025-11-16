#include "Agent.h"   // 이 cpp파일의 '설계도'(.h)를 가져옴
#include <cstdlib>   // rand() (무작위), RAND_MAX (최대 난수값)
#include <ctime>     // time() (난수 시드용)
#include <iostream>  // (디버깅용)
#include <stdexcept> // (오류 처리용)

/*
 * [생성자 구현]
 * 'Agent::'는 "Agent 클래스에 소속된"이라는 의미입니다.
 */
Agent::Agent(int grid_width, int grid_height, int num_actions)
    : m_num_actions(num_actions), // 멤버 변수 초기화 리스트
    m_alpha(0.1),             // m_alpha를 0.1로 설정
    m_gamma(0.9),             // m_gamma를 0.9로 설정
    m_epsilon(0.1)            // m_epsilon을 0.1로 설정
{
    // Q-테이블(파일 캐비닛)의 크기를 설정합니다.

    // 1. 'resize(grid_height, ...)'
    //    : Y좌표 서랍을 grid_height (예: 5)개 만듭니다.
    m_q_table.resize(grid_height,

        // 2. 'vector<vector<double>>(grid_width, ...)'
        //    : 각 서랍 안에 X좌표 폴더를 grid_width (예: 5)개 만듭니다.
        std::vector<std::vector<double>>(grid_width,

            // 3. 'vector<double>(num_actions, 0.0)'
            //    : 각 폴더 안에, num_actions (4)개짜리 점수표를 만들고
            //      모든 점수를 0.0 (기본값)으로 초기화합니다.
            std::vector<double>(num_actions, 0.0)
        )
    );

    // rand() 함수가 매번 다른 값을 갖도록 '시드'를 설정합니다.
    // (이 코드는 프로그램 전체에서 딱 한 번만 실행되면 됩니다)
    srand(static_cast<unsigned int>(time(0)));
}

/*
 * [핵심 알고리즘 1: 행동 선택 (입실론-탐욕) 구현]
 */
int Agent::chooseAction(const State& state, bool greedy) {

    // (double)rand() / RAND_MAX 는 0.0 ~ 1.0 사이의 무작위 실수를 생성합니다.
    double random_value = (double)rand() / RAND_MAX; // 예: 0.456

    // 1. "활용" (Exploitation) 조건
    //    - greedy가 true이거나 (테스트 주행 모드)
    //    - 또는, 무작위 값이 탐험 확률(0.1)보다 '크거나 같을' 때 (즉, 90% 확률)
    if (greedy || random_value >= m_epsilon) {

        // "전문가 모드"
        // : 헬퍼 함수를 호출해, 현재 state의 파일 캐비닛에서
        //   가장 점수가 높은 행동(action)을 반환합니다.
        return getBestAction(state);
    }
    // 2. "탐험" (Exploitation) 조건
    //    (위 if문이 거짓일 때, 즉 10% 확률, 예: random_value = 0.05)
    else {

        // "탐험가 모드"
        // : Q-테이블을 무시하고, 0~3 사이의 무작위 정수를 반환합니다.
        //   (rand() % 4 는 0, 1, 2, 3 중 하나를 반환)
        return rand() % m_num_actions;
    }
}

/*
 * [핵심 알고리즘 2: 학습 (벨만 방정식) 구현]
 * * "경험 한 조각(s, a, r, s')을 바탕으로 Q-테이블의 숫자 '하나'를 갱신!"
 * * s:      방금 '있었던' 상태 (state)
 * a:      방금 '했던' 행동 (action)
 * r:      그 행동으로 '받은' 보상 (reward)
 * s_prime: 그 결과 '도착한' 다음 상태 (next state)
 * done:   에피소드가 '끝났는지' (arrived at Goal)
 */
void Agent::learn(const State& s, int action, double reward, const State& s_prime, bool done) {

    // [벨만 방정식]
    // Q(s, a) = Q(s, a) + α * (r + γ * max_a'Q(s', a') - Q(s, a))

    // 1. Q(s, a) : "옛날 점수"
    //    파일 캐비닛에서 [s.y] 서랍, [s.x] 폴더를 열고,
    //    방금 한 [action]의 점수를 읽어옵니다. (학습 전의 '낡은' 지식)
    double old_q = m_q_table[s.y][s.x][action];

    // 2. max_a'Q(s', a') : "미래의 최고 점수"
    double max_future_q = 0.0; // 기본값 0
    if (!done) {
        // 만약 에피소드가 '안 끝났다면' (즉, Goal이 아니라면)
        // '미래'가 존재합니다.
        // 헬퍼 함수를 호출해, '다음 상태(s_prime)'의 파일 캐비닛 폴더에서
        // 4방향 중 가장 높은 점수를 가져옵니다.
        max_future_q = getMaxQ(s_prime);
    }
    // (만약 'done'이면, 미래가 없으므로 max_future_q는 0.0 입니다)

    // 3. r + γ * max_a'Q(s', a') : "학습 목표(Target) 점수"
    //    "이번에 즉시 받은 보상(reward)" + (0.9 * "미래의 최고 점수")
    //    이것이 우리가 생각하는 '이상적인' Q-값입니다.
    double target = reward + m_gamma * max_future_q;

    // 4. (Target - old_q) : "오차(Error)"
    //    "내가 생각한 이상적인 값"과 "내 낡은 지식"의 차이
    double temporal_difference_error = target - old_q;

    // 5. [학습!] old_q + α * (Error) = "새로운 점수"
    //    "낡은 지식"에다 "오차의 10%(m_alpha)"만 살짝 더해서
    //    "새로운 지식(new_q)"을 만듭니다. (천천히 학습)
    double new_q = old_q + (m_alpha * temporal_difference_error);

    // 6. Q-테이블(파일 캐비닛)의 점수를 갱신
    //    파일 캐비닛의 [s.y][s.x][action] 위치에,
    //    '낡은 점수(old_q)'를 버리고 '새로운 점수(new_q)'를 덮어씁니다.
    m_q_table[s.y][s.x][action] = new_q;
}


// --- 헬퍼 함수 구현 ---

/*
 * [getMaxQ 구현]
 * "특정 state의 파일 캐비닛 폴더에서 '최고 점수(double)' 찾기"
 */
double Agent::getMaxQ(const State& state) {
    double max_q = -1e9; // -10억 (아주 작은 값)으로 시작

    // 4개의 행동(action = 0, 1, 2, 3)을 모두 순회
    for (int a = 0; a < m_num_actions; ++a) {

        // 현재 폴더 [state.y][state.x]에서 행동 [a]의 점수를 읽음
        double current_q = m_q_table[state.y][state.x][a];

        // 만약 이 점수가 '지금까지 본 최고 점수(max_q)'보다 크다면
        if (current_q > max_q) {
            max_q = current_q; // 최고 점수를 갱신
        }
    }
    return max_q; // 찾은 최고 점수를 반환
}

/*
 * [getBestAction 구현]
 * "특정 state의 파일 캐비닛 폴더에서 '최고 점수를 가진 행동(int)' 찾기"
 */
int Agent::getBestAction(const State& state) {
    double max_q = -1e9; // 최고 점수를 추적
    int best_action = 0; // 최고 점수를 가진 '행동(action)'을 추적

    // 4개의 행동(action = 0, 1, 2, 3)을 모두 순회
    for (int a = 0; a < m_num_actions; ++a) {

        // 현재 폴더 [state.y][state.x]에서 행동 [a]의 점수를 읽음
        double current_q = m_q_table[state.y][state.x][a];

        // 만약 이 점수가 '지금까지 본 최고 점수(max_q)'보다 크다면
        if (current_q > max_q) {
            max_q = current_q; // 최고 점수를 갱신
            best_action = a;   // [!] 최고 점수를 가진 '행동(a)'을 갱신
        }
    }
    return best_action; // 찾은 최고의 '행동(action)'을 반환
}