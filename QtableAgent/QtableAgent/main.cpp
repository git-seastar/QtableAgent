#include <iostream>   // cout, endl
#include <chrono>     // 시간 관련
#include <thread>     // 딜레이(sleep) 기능

#include "Environment.h" // 우리가 만든 환경 클래스
#include "Agent.h"       // 우리가 만든 AI 클래스

const int MAX_EPISODES = 10000; // 총 학습 시도 횟수

int main() {

    // 1. 환경(맵)과 AI(에이전트) 객체를 '생성'
    //    (이때 각 클래스의 '생성자'가 호출됨)
    Environment env(5, 5); // 5x5 맵
    Agent agent(env.getWidth(), env.getHeight(), env.getNumActions());

    std::cout << "학습을 시작합니다 (총 " << MAX_EPISODES << "회)\n";

    // --- [학습 루프] ---
    // 에피소드(미로 찾기 1회 시도)를 MAX_EPISODES 만큼 반복
    for (int episode = 0; episode < MAX_EPISODES; ++episode) {

        // [에피소드 시작]
        State s = env.reset(); // 에이전트를 'S' 출발점으로 리셋
        bool done = false;     // '도착' 플래그를 false로 초기화

        // 'done'이 true가 될 때까지 (즉, 'G'에 도착할 때까지) 무한 반복
        while (!done) {

            // 1. [행동] AI가 현재 상태 's'를 보고 행동 'a'를 결정
            // (학습 중이므로 greedy = false가 기본값 -> 10% 탐험)
            int a = agent.chooseAction(s); // 🎯 알고리즘 1 호출

            // 2. [반응] 환경(맵)이 AI의 행동 'a'에 대한 결과를 계산
            State s_prime; // 다음 상태 (결과를 담을 빈 변수)
            double r;      // 보상 (결과를 담을 빈 변수)
            // (step 함수가 s_prime, r, done 변수의 값을 채워줌)
            env.step(a, s_prime, r, done, s);

            // 3. [학습] AI가 방금 얻은 '경험(s, a, r, s', done)'을 바탕으로 학습
            agent.learn(s, a, r, s_prime, done); // 🎯 알고리즘 2 호출

            // 4. [이동] AI의 현재 상태를 '다음 상태(s_prime)'로 업데이트
            s = s_prime;
        }

        // 1000번에 한 번씩 학습 진행 상황 출력
        if ((episode + 1) % 1000 == 0) {
            std::cout << "... " << (episode + 1) << "회 학습 완료\n";
        }
    }
    std::cout << "--- 학습 완료 --- \n";

    // --- [테스트 주행 루프] ---
    std::cout << "학습된 정책으로 주행 시작:\n";
    State s = env.reset(); // 다시 'S' 출발점으로
    bool done = false;

    while (!done) {
        env.print(s); // 현재 맵 상태 + 에이전트 위치('A') 출력

        // 1. [행동] AI가 행동 결정
        //    [중요!] 'greedy = true'로 설정
        //    -> 100% '활용' 모드 (탐험 절대 안 함)
        int a = agent.chooseAction(s, true);

        // 2. [반응] 환경이 결과 계산
        double r;
        env.step(a, s, r, done, s); // s 변수 자체가 다음 상태로 업데이트됨

        // 3. [시각화] 0.2초간 프로그램을 잠시 멈춤
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    env.print(s); // 최종 도착 상태 출력
    std::cout << "도착!" << std::endl;

    return 0; // 프로그램 정상 종료
}