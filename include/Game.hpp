/******************************************************************************/
/*                                                                            */
/*                                                                ###         */
/*   Character.hpp                                                ###         */
/*                                                            #######         */
/*   By:Thomas/Melvin </>                                    ##    ##         */
/*                                                           ##   ###         */
/*   Created: 2026/01/28 9:41:16 by Thomas/Melvin        #   #######          */
/*   Updated: 2026/01/29 9:42:12 by Thomas/Melvin                             */
/*                                                                            */
/******************************************************************************/

#ifndef GAME_HPP
#define GAME_HPP

#include "Character.hpp"

class Game {
public:
    Game();
    Game(const Game& other);
    Game& operator=(const Game& other);
    ~Game();

    void start();

private:
    Character _mainCharacter;
};

#endif
