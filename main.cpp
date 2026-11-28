#include <iostream>
#include <fstream>
#include <SFML/Graphics.hpp>

using namespace std;

int main()
{
    const int ROWS = 15;
    const int COLUMNS = 21;
    const float TILE = 40.f;

    //0 path
    //1 wall
    //2 trap
    //3  door
    // 4 key of door 

    int dungeon[ROWS][COLUMNS] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,1,0,0,0,1},
        {1,1,1,1,1,1,1,0,1,0,1,0,1,1,1,0,1,1,1,0,1},
        {1,0,0,0,0,0,1,0,1,0,1,0,1,0,0,0,0,0,0,0,1},
        {1,0,1,0,1,1,1,0,1,0,1,0,1,1,1,1,1,1,1,0,1},
        {1,0,1,0,0,0,0,0,1,0,1,0,0,0,1,0,1,0,0,0,1},
        {1,0,1,1,1,1,1,1,1,1,1,1,1,0,1,0,1,0,1,1,1},
        {1,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1},
        {1,0,1,1,1,0,1,1,1,1,1,1,1,2,1,0,1,1,1,0,1},
        {1,0,1,0,0,0,2,0,0,0,0,0,1,0,0,0,1,0,0,0,1},
        {1,0,1,0,1,1,1,0,1,0,1,0,1,0,1,1,1,0,1,0,1},
        {1,0,1,0,1,0,0,0,1,0,1,0,1,0,0,0,1,0,1,0,1},
        {1,0,1,0,1,0,1,1,1,0,1,1,1,1,1,0,1,1,1,0,1},
        {1,0,0,0,1,0,0,4,1,0,0,0,0,0,0,0,0,0,0,0,3},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    int playerRow = 1;
    int playerColumn = 1;

    int lives = 3;

    bool hasWon = false;
    bool hasKey = false;

    int score = 0;
    int highScore = 0;

    bool showMenu = true;
    int trapTimer = 0;
    bool gameOver = false;

    ifstream readFile("highscore.txt");

    if (readFile.is_open())
    {
    readFile >> highScore;
    readFile.close();
    }

    sf::RenderWindow window(
        sf::VideoMode({840, 650}),
        "Escape the Dungeon"
    );

    window.setFramerateLimit(60);

    // player
    sf::CircleShape player(14.f);

    player.setFillColor(sf::Color(45, 160, 225));
    player.setOutlineThickness(3.f);
    player.setOutlineColor(sf::Color(180, 220, 255));
    player.setPosition({46.f, 96.f});

    // wall blocks
    sf::RectangleShape wallBlocks({36.f, 36.f});

    wallBlocks.setFillColor(sf::Color(48, 53, 68));
    wallBlocks.setOutlineThickness(2.f);
    wallBlocks.setOutlineColor(sf::Color(105, 112, 132));

    // menu button
    sf::RectangleShape startButton({200.f, 60.f});

    startButton.setPosition({320.f, 250.f});
    startButton.setFillColor(sf::Color(74, 57, 30));
    startButton.setOutlineThickness(3.f);
    startButton.setOutlineColor(sf::Color(190, 151, 75));

    // reset button
    sf::RectangleShape resetButton({110.f, 36.f});

    resetButton.setPosition({715.f, 7.f});
    resetButton.setFillColor(sf::Color(75, 31, 40));
    resetButton.setOutlineThickness(2.f);
    resetButton.setOutlineColor(sf::Color(160, 75, 82));

    const float TOOLBAR_HEIGHT = 50.f;

    // toolbar
    sf::RectangleShape toolbar({840.f, TOOLBAR_HEIGHT});

    toolbar.setPosition({0.f, 0.f});
    toolbar.setFillColor(sf::Color(10, 12, 23));
    toolbar.setOutlineThickness(2.f);
    toolbar.setOutlineColor(sf::Color(112, 94, 61));
    //three lives circle
    sf::CircleShape life1(10.f);
    sf::CircleShape life2(10.f);
    sf::CircleShape life3(10.f);
     // position of the lives circle
    life1.setPosition({600.f, 15.f});
    life2.setPosition({630.f, 15.f});
    life3.setPosition({660.f, 15.f});
    // Initial colour of lives circle
   life1.setFillColor(sf::Color::Red);
   life2.setFillColor(sf::Color::Red);
   life3.setFillColor(sf::Color::Red);


    sf::Font font;

    if (!font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
    {
        cout << "Font could not be loaded!" << endl;
        return -1;
    }

    // menu title
    sf::Text title(font, "ESCAPE THE DUNGEON", 32);

    title.setFillColor(sf::Color(255, 210, 100));
    title.setOutlineColor(sf::Color(120, 70, 10));
    title.setOutlineThickness(2.f);
    title.setPosition({220.f, 140.f});

    // start text
    sf::Text startText(font, "START", 25);

    startText.setFillColor(sf::Color::White);
    startText.setPosition({375.f, 265.f});

    // reset text
    sf::Text resetText(font, "RESET", 18);

    resetText.setFillColor(sf::Color::White);
    resetText.setPosition({742.f, 13.f});

    //gameover text
    sf::Text gameOverText(font, "GAME OVER", 40);

    gameOverText.setFillColor(sf::Color(255, 50, 50));
    gameOverText.setOutlineColor(sf::Color(120, 0, 0));
    gameOverText.setOutlineThickness(2.f);
    gameOverText.setPosition({300.f, 300.f});
    // Score text
     sf::Text scoreText(font, "Score: 0", 20);
     scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({20.f, 12.f});

    // High score text
    sf::Text highScoreText(font, "High Score: 0", 20);
    highScoreText.setFillColor(sf::Color(255, 210, 100));
    highScoreText.setPosition({250.f, 12.f});

    //you win text
    sf::Text winText(font, "YOU WIN", 80);
      winText.setFillColor(sf::Color::Green);
       winText.setPosition({240.f, 300.f});

    // background
    sf::RectangleShape menuBackground({840.f, 650.f});

    menuBackground.setFillColor(sf::Color(10, 12, 23));

    while (window.isOpen())
    {
        // handles events
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                int newRow = playerRow;
                int newColumn = playerColumn;

                if (showMenu == false && gameOver == false && hasWon == false && trapTimer == 0)
                {
                    if (key->code == sf::Keyboard::Key::W)
                    {
                        newRow--;

                        if (newRow >= 0 && dungeon[newRow][newColumn] != 1)
                        {
                            playerRow = newRow;
                            playerColumn = newColumn;
                            player.move({0.f, -40.f});
                        }
                    }

                    else if (key->code == sf::Keyboard::Key::S)
                    {
                        newRow++;

                        if (newRow < ROWS && dungeon[newRow][newColumn] != 1)
                        {
                            playerRow = newRow;
                            playerColumn = newColumn;
                            player.move({0.f, 40.f});
                        }
                    }

                    else if (key->code == sf::Keyboard::Key::A)
                    {
                        newColumn--;

                        if (newColumn >= 0 && dungeon[newRow][newColumn] != 1)
                        {
                            playerRow = newRow;
                            playerColumn = newColumn;
                            player.move({-40.f, 0.f});
                        }
                    }

                    else if (key->code == sf::Keyboard::Key::D)
                    {
                        newColumn++;

                        if (newColumn < COLUMNS && dungeon[newRow][newColumn] != 1)
                        {
                            playerRow = newRow;
                            playerColumn = newColumn;
                            player.move({40.f, 0.f});
                        }
                    }

                    // checking trap 
                    if (dungeon[newRow][newColumn] == 2)
                    {
                        lives--;

                        if (lives == 0)
                        {
                            gameOver = true;
                        }

                        trapTimer = 30;
                    }
                    if (dungeon[playerRow][playerColumn] == 3 && hasKey == true && hasWon == false)//check player has key and has noy won
                    {
                       hasWon = true;
                       score += 100;

                       
                        if (score > highScore)
                    {
                      highScore = score;

                       ofstream writeFile("highscore.txt");

                       if (writeFile.is_open())
                     {
                     writeFile << highScore;
                     writeFile.close();
                     }
                    }
                    }
                    
                    if (dungeon[playerRow][playerColumn] == 4 && hasKey == false)
                    {
                      hasKey = true;
                      score += 20;
                    }
                }
            }

            else if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    sf::Vector2f mousePosition(
                        static_cast<float>(mouse->position.x),
                        static_cast<float>(mouse->position.y)
                    );

                    if (showMenu == true)
                    {
                        if (startButton.getGlobalBounds().contains(mousePosition))
                        {
                            showMenu = false;
                        }
                    }

                    else
                    {
                        if (resetButton.getGlobalBounds().contains(mousePosition))
                        {
                            playerRow = 1;
                            playerColumn = 1;
                            player.setPosition({46.f, 96.f});
                            lives = 3;
                            gameOver = false;
                            trapTimer = 0;
                            hasWon = false;
                             hasKey = false;
                             score = 0;
                        }
                    }
                }
            }
        }
         if (lives == 3)
        {
            life1.setFillColor(sf::Color::Red);
            life2.setFillColor(sf::Color::Red);
            life3.setFillColor(sf::Color::Red);
        }
        else if (lives == 2)
        {
            life1.setFillColor(sf::Color::Red);
            life2.setFillColor(sf::Color::Red);
            life3.setFillColor(sf::Color(60, 60, 60));
        }
        else if (lives == 1)
        {
            life1.setFillColor(sf::Color::Red);
            life2.setFillColor(sf::Color(60, 60, 60));
            life3.setFillColor(sf::Color(60, 60, 60));
        }
        else
        {
            life1.setFillColor(sf::Color(60, 60, 60));
            life2.setFillColor(sf::Color(60, 60, 60));
            life3.setFillColor(sf::Color(60, 60, 60));
        }
        scoreText.setString("Score: " + to_string(score));
        highScoreText.setString("High Score: " + to_string(highScore));


        window.clear(sf::Color(10, 12, 23));

        if (showMenu == true)
        {
            window.draw(menuBackground);
            window.draw(title);
            window.draw(startButton);
            window.draw(startText);
        }

        else
        {
            window.draw(toolbar);


        // Draw score and high score
        window.draw(scoreText);
        window.draw(highScoreText);
            //draw lives
            window.draw(life1);
              window.draw(life2);
             window.draw(life3);

            // MAZE DRAW
            for (int r = 0; r < ROWS; r++)
            {
                for (int c = 0; c < COLUMNS; c++)
                {
                    sf::RectangleShape path({36.f, 36.f});

                    path.setPosition({
                        c * TILE + 2.f,
                        r * TILE + TOOLBAR_HEIGHT + 2.f
                    });

                    // dark navy floor
                    path.setFillColor(sf::Color(24, 27, 45));
                    path.setOutlineThickness(1.f);
                    path.setOutlineColor(sf::Color(32, 35, 52));

                    window.draw(path);

                    // castle  stone walls
                    if (dungeon[r][c] == 1)
                    {
                        float x = c * TILE + 2.f;
                        float y = r * TILE + TOOLBAR_HEIGHT + 2.f;

                        // dark outer border 
                        sf::RectangleShape stoneBase({36.f, 36.f});
                        stoneBase.setPosition({x, y});
                        stoneBase.setFillColor(sf::Color(25, 29, 29));

                        window.draw(stoneBase);

                        // main stone surface 
                        sf::RectangleShape stoneFace({32.f, 32.f});
                        stoneFace.setPosition({x + 2.f, y + 2.f});

                        if ((r + c) % 2 == 0)
                            stoneFace.setFillColor(sf::Color(91, 96, 87));
                        else
                            stoneFace.setFillColor(sf::Color(79, 85, 78));

                        window.draw(stoneFace);

                        // top highlight
                        sf::RectangleShape topHighlight({30.f, 3.f});
                        topHighlight.setPosition({x + 3.f, y + 3.f});
                        topHighlight.setFillColor(sf::Color(150, 155, 142));

                        window.draw(topHighlight);

                        // left highlight
                        sf::RectangleShape leftHighlight({3.f, 26.f});
                        leftHighlight.setPosition({x + 3.f, y + 6.f});
                        leftHighlight.setFillColor(sf::Color(125, 132, 119));

                        window.draw(leftHighlight);

                        // bottom shadow
                        sf::RectangleShape bottomShadow({30.f, 3.f});
                        bottomShadow.setPosition({x + 3.f, y + 30.f});
                        bottomShadow.setFillColor(sf::Color(38, 42, 39));

                        window.draw(bottomShadow);

                        // right shadow
                        sf::RectangleShape rightShadow({3.f, 26.f});
                        rightShadow.setPosition({x + 30.f, y + 6.f});
                        rightShadow.setFillColor(sf::Color(48, 53, 48));

                        window.draw(rightShadow);

                        // inner stone line 
                        sf::RectangleShape innerLine({24.f, 1.f});
                        innerLine.setPosition({x + 6.f, y + 9.f});
                        innerLine.setFillColor(sf::Color(105, 110, 100));

                        window.draw(innerLine);
                    }

                    // door
                    if (dungeon[r][c] == 3)
                    {
                        sf::RectangleShape door({30.f, 34.f});

                        door.setPosition({
                            c * TILE + 5.f,
                            r * TILE + TOOLBAR_HEIGHT + 3.f
                        });

                        door.setFillColor(sf::Color(65, 42, 29));
                        door.setOutlineThickness(3.f);
                        door.setOutlineColor(sf::Color(190, 151, 75));

                        window.draw(door);

                        //door handle
                        sf::CircleShape handle(3.f);

                        handle.setPosition({
                            c * TILE + 27.f,
                            r * TILE + TOOLBAR_HEIGHT + 18.f
                        });

                        handle.setFillColor(sf::Color(235, 190, 90));

                        window.draw(handle);
                    }
                    if (dungeon[r][c] == 4 && hasKey == false)
                    {
                     sf::CircleShape key(8.f);

                     key.setPosition({
                       c * TILE + 12.f,
                     r * TILE + TOOLBAR_HEIGHT + 12.f
                     });

                       key.setFillColor(sf::Color(255, 215, 0));
                      key.setOutlineThickness(2.f);
                      key.setOutlineColor(sf::Color(255, 245, 180));

                     window.draw(key);
                    }

                    // trap
                    if (dungeon[r][c] == 2)
                    {
                        sf::CircleShape trap(13.f);

                        trap.setPosition({
                            c * TILE + 7.f,
                            r * TILE + TOOLBAR_HEIGHT + 7.f
                        });

                        trap.setFillColor(sf::Color(135, 28, 42));
                        trap.setOutlineThickness(3.f);
                        trap.setOutlineColor(sf::Color(210, 100, 55));

                        window.draw(trap);
                    }
                }
            }

            window.draw(player);

            if (gameOver == true)
            {
                window.draw(gameOverText);
            }
            if (hasWon == true)
            {
               window.draw(winText);
            }    

            window.draw(resetButton);
            window.draw(resetText);
        }

        window.display();

        if (trapTimer > 0)
        {
            trapTimer--;

            if (trapTimer == 0)
            {
                playerRow = 1;
                playerColumn = 1;
                player.setPosition({46.f, 96.f});
            }
        }
    }

    return 0;
}