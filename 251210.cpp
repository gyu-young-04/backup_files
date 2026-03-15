#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>

using namespace std;

float l1 = 150.0f;     // 링크1 길이
float l2 = 100.0f;     // 링크2 길이

// 역기구학 계산 (x, y 목표점 → θ1, θ2 출력)
bool inverseKinematics(float x, float y, float &th1, float &th2) {
    float d = sqrt(x*x + y*y);
    
    // 도달 불가능한 경우 (두 링크 길이 합보다 멀리 있음)
    if (d > l1 + l2) return false;
    
    // θ2 계산
    float cos2 = (x*x + y*y - l1*l1 - l2*l2) / (2*l1*l2);
    th2 = acos(cos2);
    
    // θ1 계산
    float k1 = l1 + l2 * cos(th2);
    float k2 = l2 * sin(th2);
    th1 = atan2(y, x) - atan2(k2, k1);
    
    return true;
}

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Two-Link Planar Robot Arm");

    window.setFramerateLimit(60);

    float targetX = 300, targetY = 100;
    float th1 = 0, th2 = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // 마우스 클릭 시 목표점 변경
            if (event.type == sf::Event::MouseButtonPressed) {
                targetX = event.mouseButton.x - 400; // 원점(400,300) 기준으로 변환
                targetY = 300 - event.mouseButton.y;

                inverseKinematics(targetX, targetY, th1, th2);
            }
        }

        // Forward Kinematics로 좌표 계산
        float x0 = 0, y0 = 0;
        float x1 = l1 * cos(th1);
        float y1 = l1 * sin(th1);
        float x2 = x1 + l2 * cos(th1 + th2);
        float y2 = y1 + l2 * sin(th1 + th2);

        // 화면 중앙 좌표로 변환
        float sx0 = x0 + 400, sy0 = 300 - y0;
        float sx1 = x1 + 400, sy1 = 300 - y1;
        float sx2 = x2 + 400, sy2 = 300 - y2;

        window.clear(sf::Color::Black);

        // 링크 1
        sf::Vertex line1[] = {
            sf::Vertex(sf::Vector2f(sx0, sy0), sf::Color::White),
            sf::Vertex(sf::Vector2f(sx1, sy1), sf::Color::White)
        };
        window.draw(line1, 2, sf::Lines);

        // 링크 2
        sf::Vertex line2[] = {
            sf::Vertex(sf::Vector2f(sx1, sy1), sf::Color::Green),
            sf::Vertex(sf::Vector2f(sx2, sy2), sf::Color::Green)
        };
        window.draw(line2, 2, sf::Lines);

        // 목표점
        sf::CircleShape target(5);
        target.setFillColor(sf::Color::Red);
        target.setPosition(targetX + 400 - 5, 300 - targetY - 5);
        window.draw(target);

        window.display();
    }

    return 0;
}
