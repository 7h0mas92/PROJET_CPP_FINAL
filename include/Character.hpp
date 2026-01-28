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


#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <string>

class Character {
public:
    Character();
    Character(const Character& other);
    Character& operator=(const Character& other);
    ~Character();

    void speak() const;

private:
    std::string _name;
};

#endif
