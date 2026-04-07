#include <iostream>
#include <random>

enum class State
{
    WAIT,
    WALK,
    ATTACK,
    REST,
    PET,
};

int main()
{
    bool bEnemyPresent = false;
    bool bHasPet = false;
    char choice;

    State state = State::WAIT;

    std::random_device rd; //creates random seed so the same numbers aren't being reused
    std::mt19937 gen(rd()); //pseudo random number generator, rd seeds it so the sequence is different every time the program runs
    std::uniform_int_distribution<> coin(0, 1); //tells generator what numbers I want, will produce integers along an even range so everything has the same probability

    std::string s;
    while (s != "q")
    {
        std::cout << "Type '1' to wait, '2' to move, '3' to attack, '4' to rest";

        if (bHasPet)
        {
            std::cout << ", '5' to pet";
        }

        std::cout << " or 'q' to quit";

        std::cin >> s;

        if (s == "1")
        {
            state = State::WAIT;
        }

        else if (s == "2")
        {
            state = State::WALK;
        }

        else if (s == "3")
        {
            state = State::ATTACK;
        }

        else if (s == "4")
        {
            state = State::REST;
        }

        else if (bHasPet)
        {
            if (s == "5")
            {
                state = State::PET;
            }
        }

        switch (state)
        {
            case State::WAIT:
                std::cout << "You wait...\n";
                if (!bEnemyPresent && !bHasPet)
                {
                    if (coin(gen))
                    {
                        std::cout << "You hear some rustling in the grass, but when you look around the noise stops\n\n";
                    }

                    else
                    {
                        std::cout << "A small creature, the color of fire with a long snout and wings jumps out of the grass and looks at you. It seems to have been following you for a while\n";
                        std::cout << "Do you wish to tame this creature? [Y/N]\n";
                        std::cin >> choice;

                        if (choice == 'Y' || choice == 'y')
                        {
                            if (coin(gen))
                            {
                                std::cout << "The creature jumps in excitement and follows you on your adventures\n\n";
                                bHasPet = true;
                            }

                            else
                            {
                                std::cout << "The creature snorts and jumps back into the grass. Maybe you'll see it again\n\n";
                            }
                        }

                        else if (choice == 'N' || choice == 'n')
                        {
                            if (coin(gen))
                            {
                                std::cout << "You turn to leave, however, when you keep looking back you can see the red creature following you. Seems you were given no choice\n\n";
                                bHasPet = true;
                            }

                            else
                            {
                                std::cout << "The creature watches as you walk away. You can hear the sad whines coming from it, but you don't turn around\n\n";
                            }
                        }
                    }
                }

                else if (!bEnemyPresent)
                {
                    if (coin(gen))
                    {
                        bEnemyPresent = true;
                        std::cout << "Enemy appeared!\n\n";
                    }

                    else
                    {
                        std::cout << "Nothing happens\n\n";
                    }
                }

                else
                {
                    if (coin(gen))
                    {
                        std::cout << "The enemy just looks at you while you both stand there waiting\n\n";
                    }

                    else
                    {
                        std::cout << "The enemy attacks while you stand there\n\n";
                    }
                }
                break;

            case State::WALK:
                std::cout << "You walk...\n";
                if (!bEnemyPresent)
                {
                    if (coin(gen))
                    {
                        bEnemyPresent = true;
                        std::cout << "You run into an enemy on your travels\n\n";
                    }

                    else
                    {
                        std::cout << "There's just road, and more road...\n\n";
                    }
                }

                else
                {
                    if (coin(gen))
                    {
                        std::cout << "The enemy watches in confusion as you just walk away\n\n";
                        bEnemyPresent = false;
                    }

                    else
                    {
                        std::cout << "The enemy stops you from leaving!\n\n";
                    }
                }
                break;

            case State::ATTACK:
                std::cout << "You attack...\n";
                if (!bEnemyPresent)
                {
                    if (coin(gen))
                    {
                        std::cout << "You thought you spotted something on your travels! You swung at it... and then noticed it was your own shadow\n\n";
                    }

                    else
                    {
                        std::cout << "You decide to practice your swing and give a mighty battle cry in the process! However, it seems you gave a show in the process as plenty of heads turn your way\n\n";
                    }
                }

                else
                {
                    if (coin(gen))
                    {
                        std::cout << "You give a mighty swing and defeat your enemy!\n\n";
                        bEnemyPresent = false;
                    }

                    else
                    {
                        std::cout << "You missed! Maybe give it another try\n\n";
                    }
                }
                break;

            case State::REST:
                std::cout << "You decide to rest...\n";
                if (!bEnemyPresent)
                {
                    if (coin(gen))
                    {
                        std::cout << "After a long day of traveling you decide to rest and continue on later\n\n";
                    }

                    else
                    {
                        std::cout << "You decide to rest, closing your eyes you drift off into a deep sleep...\n";
                        std::cout << "However, your sleep is interrupted by a loud crash, signifying that an enemy is nearby\n\n";
                        bEnemyPresent = true;
                    }
                }

                else
                {
                    if (coin(gen))
                    {
                        std::cout << "As you lay down for a nap in the midst of battle your enemy decides that it is also a great time for a nap.\n";
                        std::cout << "When you wake you see your enemy is no longer there, but a note was left behind expressing their gratitude for the company\n\n";
                        bEnemyPresent = false;
                    }

                    else
                    {
                        std::cout << "You go to lay down for a nap but your enemy swings their sword, not letting you slumber\n\n";
                    }
                }
                break;

            case State::PET:
                std::cout << "You turn to your pet and smile...\n";
                if (!bEnemyPresent)
                {
                    if (coin(gen))
                    {
                        std::cout << "Your pet jumps into your lap and snuggles into you\n\n";
                    }

                    else
                    {
                        std::cout << "You and your pet decide that a game of fetch was in order. You watch the creature bounding after the ball\n\n";
                    }
                }

                else
                {
                    if (coin(gen))
                    {
                        std::cout << "Your enemy looks at the pet behind you and quickly runs away screaming!\n\n";
                        bEnemyPresent = false;
                    }

                    else
                    {
                        std::cout << "Your pet leaps at the enemy. You are unsure if it is attacking or wanting to play. Either way you watch as your pet runs over for pets after the enemy is laying on the ground defeated\n\n";
                        bEnemyPresent = false;
                    }
                }
                break;
        }
    }
}