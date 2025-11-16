#pragma once
#include <vector>
#include "Environment.h" // State 구조체를 사용하기 위해 포함

/*
 * Agent 클래스 (AI 플레이어)
 *
 * "AI의 설계도"입니다.
 * AI가 무엇을 '알아야' 하고(멤버 변수), 무엇을 '할 수' 있는지(멤버 함수)를 정의합니다.
 */
class Agent {
public: // '공개' 함수들: main.cpp 같은 외부에서 호출할 수 있는 기능들

    /*
     * [생성자]
     * Agent 객체가 처음 '생성'될 때(예: Agent agent(...)) 호출되는 특별한 함수입니다.
     * AI의 두뇌(Q-테이블)를 초기화하고 하이퍼파라미터를 설정합니다.
     */
    Agent(int grid_width, int grid_height, int num_actions);

    /*
     * [핵심 알고리즘 1: 행동 선택]
     * "현재 'state' 위치에서, 이제 무슨 행동을 할까?"를 결정합니다.
     * 'greedy' 매개변수:
     * - false (기본값): 학습 중. 10% '탐험' + 90% '활용'
     * - true: 테스트 중. 100% '활용' (가장 좋은 길로만 감)
     */
    int chooseAction(const State& state, bool greedy = false);

    /*
     * [핵심 알고리즘 2: 학습]
     * "방금 한 행동의 결과를 보고, 내 두뇌(Q-테이블)를 업데이트(학습)하자!"
     * 이것이 벨만 방정식이 구현되는 곳입니다.
     */
    void learn(const State& s, int action, double reward, const State& s_prime, bool done);

private: // '비공개' 함수/변수들: 이 클래스 '내부'에서만 사용하는 도구들

    /*
     * [헬퍼(도우미) 함수 1]
     * "현재 'state' 위치의 파일 캐비닛 폴더를 열고,
     * 4방향(상하좌우) 중 '가장 높은 점수를 가진 행동(action)'이 뭐야?"
     */
    int getBestAction(const State& state);

    /*
     * [헬퍼(도우미) 함수 2]
     * "현재 'state' 위치의 파일 캐비닛 폴더를 열고,
     * 4방향 중 '가장 높은 점수(Q-value) 그 자체'가 몇 점이야?"
     * (learn 함수가 미래를 예측할 때 사용)
     */
    double getMaxQ(const State& state);

    // --- 멤버 변수 (AI가 '알고 있는' 정보) ---

    // 하이퍼파라미터 (AI의 성격을 결정하는 상수들)
    const double m_alpha;   // 학습률 (0.1 = 10%): 새 지식을 얼마나 빠르게 받아들일지
    const double m_gamma;   // 할인율 (0.9 = 90%): 미래의 보상을 현재 얼마나 가치 있게 볼지
    const double m_epsilon; // 탐험 확률 (0.1 = 10%): 무작위로 탐험할 확률
    int m_num_actions;      // 행동의 개수 (항상 4)

    /*
     * [AI의 두뇌: 3차원 Q-테이블]
     * "파일 캐비닛"입니다.
     * vector< [Y좌표(서랍)] < [X좌표(폴더)] < [행동 4가지의 점수표(double)] > > >
     * m_q_table[y][x][action] = (y,x) 위치에서 action을 했을 때의 예상 점수
     */
    std::vector<std::vector<std::vector<double>>> m_q_table;
};