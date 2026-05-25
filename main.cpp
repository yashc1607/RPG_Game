#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

const uint32_t win_x = 400, win_y = 300;
float mov_pos = 1.0f;

enum MoveDirection
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void move_object(sf::CircleShape& shape, MoveDirection cur_dir)
{
    sf::Vector2f position = shape.getPosition();
    sf::Vector2f movement = { 0.0f, 0.0f };
    const float diameter = shape.getRadius() * 2;
    switch (cur_dir)
    {
    case MoveDirection::UP:
        if (position.y > 0)
        {
            movement.y =  - mov_pos;
        }
        break;
    case MoveDirection::DOWN:
        if (position.y + mov_pos + diameter < win_y)
        {
            movement.y = mov_pos;
        }
        break;
    case MoveDirection::LEFT:
        if (position.x > 0)
        {
            movement.x = - mov_pos;
        }
        break;
    case MoveDirection::RIGHT:
        //std::cout << "move right:" << endl;
        if (position.x + mov_pos + diameter < win_x)
        {
            movement.x = mov_pos;
        }
        break;
    }
    //std::cout << "movement:"<<movement.x << "," << movement.y << std::endl;
    //std::cout << "position:" << position.x << "," << position.y << std::endl;
    shape.move(movement);
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({ win_x, win_y }), "SFML works!"); //Initialize
    sf::CircleShape shape(30.0f,4);

    while (window.isOpen()) //main loop
    {
        while (std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                {
                    window.close();
                }
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Down))
            {
                move_object(shape, MoveDirection::DOWN);
            }
            else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Up))
            {
                move_object(shape, MoveDirection::UP);
            }
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Left))
            {
                move_object(shape, MoveDirection::LEFT);
            }
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Right))
            {
                move_object(shape, MoveDirection::RIGHT);
            }
        }

        window.clear();
        window.draw(shape);
        window.display(); 
    }

}