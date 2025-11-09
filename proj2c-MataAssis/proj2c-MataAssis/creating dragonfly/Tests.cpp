#include "Manager.h"
#include "LogManager.h"
#include "Tests.h"
#include "Clock.h"
#include "GameManager.h"
#include "Vector.h"
#include "Object.h"
#include "ObjectList.h"
#include "Event.h"
#include "EventStep.h"
#include "WorldManager.h"
#include "DisplayManager.h"
#include "InputManager.h"
#include "EventMouse.h"
#include "EventKeyboard.h"
#include "EventCollision.h"
#include "EventOut.h"
#include "Frame.h"
#include "Sprite.h"
#include "ResourceManager.h"
#include "Box.h"
#include "utility.h"
#include <cassert>
#include <cmath>
#include <stdexcept>

//Tests Below
//Tests use the assert() function where possible, meaning that as long as the given test doesn't result in termination at runtime,
//the test worked as intended. Tests that involve checking logfiles or other ways to determine whether the test worked
//will have a description of what to look for in the comments.

//All test functions are called in main() in game.cpp at runtime.

//Runs a program in the console that uses user input to run tests 
void runAllTests() {
    printf("Press key and enter to run test or quit...\n");
    printf("1 - frameOutsideLoopTest() -- success if doesn't terminate\n");
    printf("2 - frameDrawTest()\n");
    printf("3 - spriteTest() -- success if doesn't terminate\n");
    printf("4 - spriteDrawTest()\n");
    printf("5 - resourceManagerTest() -- check log\n");
    printf("6 - animationTest()\n");
    printf("7 - boxClassTest() -- success if doesn't terminate\n");
    printf("8 - boxIntersectsBoxTest() -- success if doesn't terminate\n");
    printf("9 - boxCollisionsTest()\n");
    printf("10 - musicAndSoundTest() -- check log\n");
    int response;
    std::cin >> response;
    switch (response) {
    case 1:
        frameOutsideLoopTest();
        break;
    case 2:
        frameDrawTest();
        break;
    case 3:
        spriteTest();
        break;
    case 4:
        spriteDrawTest();
        break;
    case 5:
        resourceManagerTest();
        break;
    case 6:
        animationTest();
        break;
    case 7:
        boxClassTest();
        break;
    case 8:
        boxIntersectsBoxTest();
        break;
    case 9:
        boxCollisionsTest();
        break;
    case 10:
        musicAndSoundTest();
        break;
    default:
        printf("Command unknown.\n");
    }
    //Shut down managers if necessary
    if (GM.isStarted()) {
        GM.shutDown();
    }
    if (IM.isStarted()) {
        IM.shutDown();
    }
    if (DM.isStarted()) {
        DM.shutDown();
    }
    if (LM.isStarted()) {
        LM.shutDown();
    }
}


//Uses various assert calls to check basic getter/setter Frame functionality 
//Tests that draw() fails and succeeds as expected, but does not test it in display
void frameOutsideLoopTest() {
    df::Frame f1;
    df::Frame f2(2, 2, "oo++");
    
    //test getters
    assert(f1.getHeight() == 0);
    assert(f1.getWidth() == 0);
    assert(f1.getString() == "");
    //test draw failure
    assert(f1.draw(df::Vector(0, 0), df::WHITE) == -1);

    //test getters
    assert(f2.getHeight() == 2);
    assert(f2.getWidth() == 2);
    assert(f2.getString() == "oo++");
    //test draw success
    assert(f2.draw(df::Vector(0, 0), df::WHITE) == 0);

    //test setters
    f1.setHeight(1);
    f1.setWidth(1);
    f1.setString("a");
    assert(f1.getHeight() == 1);
    assert(f1.getWidth() == 1);
    assert(f1.getString() == "a");
    //test draw success with new attributes
    assert(f1.draw(df::Vector(0, 0), df::WHITE) == 0);

    //test operator== override
    df::Frame f3(1, 1, "a");
    assert(f1 == f3);
}

//Tests drawing a frame to the screen in various positions and sizes
void frameDrawTest() {
    df::Clock clock;
    DM.startUp();
    
    //First test a 2x2 frame
    df::Frame f2(2, 2, "oo++");
    DM.drawString(df::Vector(0, 0), "Testing 2x2 frame...", df::LEFT_JUSTIFIED, df::WHITE);
    f2.draw(df::Vector(10, 10), df::WHITE);
    f2.draw(df::Vector(12, 10), df::GREEN);
    f2.draw(df::Vector(14, 10), df::RED);
    f2.draw(df::Vector(10, 12), df::BLUE);
    DM.swapBuffers();
    clock.sleep(4000);

    //Now test a 4x1 frame
    f2.setHeight(1);
    f2.setWidth(4);
    DM.drawString(df::Vector(0, 0), "Testing 4x1 frame...", df::LEFT_JUSTIFIED, df::WHITE);
    f2.draw(df::Vector(10, 10), df::WHITE);
    f2.draw(df::Vector(14, 10), df::GREEN);
    f2.draw(df::Vector(18, 10), df::RED);
    f2.draw(df::Vector(10, 11), df::BLUE);
    DM.swapBuffers();
    clock.sleep(4000);

    //Now a 1x4 frame
    f2.setHeight(4);
    f2.setWidth(1);
    DM.drawString(df::Vector(0, 0), "Testing 1x4 frame...", df::LEFT_JUSTIFIED, df::WHITE);
    f2.draw(df::Vector(10, 10), df::WHITE);
    f2.draw(df::Vector(11, 10), df::GREEN);
    f2.draw(df::Vector(12, 10), df::RED);
    f2.draw(df::Vector(10, 14), df::BLUE);
    DM.swapBuffers();
    clock.sleep(4000);

    //Now test a 3x4 in many positions
    df::Frame guy(3, 4, " O -|- | / \\");
    for (int i = 0; i < 20; i++) { //move down diagonally
        int x = i;
        int y = i;
        guy.draw(df::Vector(x, y), df::GREEN);
        DM.drawString(df::Vector(0, 0), "Testing frame in various locations...", df::LEFT_JUSTIFIED, df::WHITE);
        DM.swapBuffers();
        clock.sleep(100);
    }
    for (int i = 0; i < 20; i++) { //move up diagonally
        int x = 20 + i;
        int y = 20 - i;
        guy.draw(df::Vector(x, y), df::GREEN);
        DM.drawString(df::Vector(0, 0), "Testing frame in various locations...", df::LEFT_JUSTIFIED, df::WHITE);
        DM.swapBuffers();
        clock.sleep(100);
    }
    for (int i = 0; i < 20; i++) { //move down diagonally
        int x = 40 + i;
        int y = i;
        guy.draw(df::Vector(x, y), df::GREEN);
        DM.drawString(df::Vector(0, 0), "Testing frame in various locations...", df::LEFT_JUSTIFIED, df::WHITE);
        DM.swapBuffers();
        clock.sleep(100);
    }
    for (int i = 0; i < 20; i++) { //move up diagonally
        int x = 60 + i;
        int y = 20 - i;
        guy.draw(df::Vector(x, y), df::GREEN);
        DM.drawString(df::Vector(0, 0), "Testing frame in various locations...", df::LEFT_JUSTIFIED, df::WHITE);
        DM.swapBuffers();
        clock.sleep(100);
    }

    /*
    This test is split up into four parts, all of which are labeled on the screen.
    
    In the first test, you'll see 4 2x2 frames, in order White, Green, Red, and Blue from left to right,
    with the blue at the bottom. Below is an example:

    oooooo
    ++++++
    oo
    ++

    In the second, you'll see the same except with 4x1 frames, like this:

    oo++oo++oo++
    oo++

    In the third, 1x4 frames:

    ooo
    ooo
    +++
    +++
    o
    o
    +
    +

    In the fourth, you'll see a 3x4 frame like the one below move zig zag across the screen from left to right.

     O 
    -|-
     |
    / \

    As long as everything looks as indicated here, the test passed.
    */
}

//Tests getters and setters for a Sprite with many asserts
void spriteTest() {
    df::Sprite sprite(10);
    //check getters with default values
    assert(sprite.getColor() == df::COLOR_DEFAULT);
    df::Frame empty;
    assert(sprite.getFrame(0) == empty);
    assert(sprite.getFrameCount() == 0);
    assert(sprite.getHeight() == 0);
    assert(sprite.getLabel() == "");
    assert(sprite.getSlowdown() == 1);
    assert(sprite.getWidth() == 0);
    assert(sprite.getColor() == df::COLOR_DEFAULT);

    //check setters
    sprite.setColor(df::YELLOW);
    assert(sprite.addFrame(df::Frame(3, 1, "one")) == 0);
    sprite.setHeight(1);
    sprite.setWidth(3);
    sprite.setLabel("The Sprite!");
    sprite.setSlowdown(0);

    assert(sprite.getFrame(0) == df::Frame(3, 1, "one"));
    assert(sprite.getFrameCount() == 1);
    assert(sprite.getHeight() == 1);
    assert(sprite.getLabel() == "The Sprite!");
    assert(sprite.getSlowdown() == 0);
    assert(sprite.getWidth() == 3);
    assert(sprite.getColor() == df::YELLOW);

    //fill to max
    for (int i = 1; i <= 9; i++) {
        assert(sprite.addFrame(df::Frame()) == 0);
    }
    //check that we can't add more
    assert(sprite.addFrame(df::Frame()) == -1);
}

//Test draw() outside of game loop, not testing slowdown
void spriteDrawTest() {
    df::Sprite sprite1(5);
    sprite1.setColor(df::GREEN);
    sprite1.setHeight(2);
    sprite1.setWidth(6);
    sprite1.setSlowdown(4); //Slowdown doesn't do anything at this point in development
    sprite1.addFrame(df::Frame(6, 2, " ____ /____\\")); //frame 1
    sprite1.addFrame(df::Frame(6, 2, " ____ /___o\\")); //frame 2
    sprite1.addFrame(df::Frame(6, 2, " ____ /__o_\\")); //frame 3
    sprite1.addFrame(df::Frame(6, 2, " ____ /_o__\\")); //frame 4
    sprite1.addFrame(df::Frame(6, 2, " ____ /o___\\")); //frame 5

    df::Sprite sprite2(8);
    sprite2.setColor(df::RED);
    sprite2.setHeight(3);
    sprite2.setWidth(5);
    sprite2.setSlowdown(1); //Slowdown doesn't do anything at this point in development
    sprite2.addFrame(df::Frame(5, 3, "       *       ")); //frame 1
    sprite2.addFrame(df::Frame(5, 3, "  *   ***   *  ")); //frame 2
    sprite2.addFrame(df::Frame(5, 3, " ***  *.*  *** ")); //frame 3
    sprite2.addFrame(df::Frame(5, 3, " .** **.** *.* ")); //frame 4
    sprite2.addFrame(df::Frame(5, 3, " *** *. .* *** ")); //frame 5
    sprite2.addFrame(df::Frame(5, 3, " * .     * * * ")); //frame 6
    sprite2.addFrame(df::Frame(5, 3, "    **        *")); //frame 7
    sprite2.addFrame(df::Frame(5, 3, "    ..         ")); //frame 8

    //Draw stuff
    DM.startUp();
    df::Clock clock;
    while (1) {
        for (int i = 0; i < 5; i++) {
            DM.drawString(df::Vector(0, 0), "Testing Sprite draw() without slowdown...", df::LEFT_JUSTIFIED, df::WHITE);
            sprite1.draw(i, df::Vector(10, 10));
            DM.swapBuffers();
            clock.sleep(200);
        }
        for (int i = 0; i < 8; i++) {
            DM.drawString(df::Vector(0, 0), "Testing Sprite draw() without slowdown...", df::LEFT_JUSTIFIED, df::WHITE);
            sprite2.draw(i, df::Vector(20, 10));
            DM.swapBuffers();
            clock.sleep(200);
        }
    }

    /*
    This test passes if you see a saucer animation play out once, followed by an explosion animation
    this repeats over and over until you close the window
    */
}

//Tests resource manager functions
//Tests loading and unloading sprites
//Check log
void resourceManagerTest() {
    LM.startUp();
    LM.setFlush();
    //Test start up
    assert(RM.startUp() == 0);

    //Test succesful loads
    assert(RM.loadSprite("sprites/bullet-spr.txt", "bullet") == 0);
    assert(RM.loadSprite("sprites/explosion-spr.txt", "explosion") == 0);
    assert(RM.loadSprite("sprites/gameover-spr.txt", "gameover") == 0);
    assert(RM.loadSprite("sprites/gamestart-spr.txt", "gamestart") == 0);
    assert(RM.loadSprite("sprites/saucer-spr.txt", "saucer") == 0);
    assert(RM.loadSprite("sprites/ship-spr.txt", "ship") == 0);

    //Test loads that don't exist
    assert(RM.loadSprite("idontexist.txt", "bomb") == -1);
    
    //Test getting sprites by drawing them and seeing if they're correct
    DM.startUp();
    df::Clock clock;
    df::Vector center(DM.getHorizontal() / 2, DM.getVertical() / 2);

    df::Sprite* sprite = RM.getSprite("saucer");
    for (int i = 0; i < sprite->getFrameCount(); i++) {
        DM.drawString(df::Vector(0, 0), "Testing Resource Manager loading sprite Saucer...", df::LEFT_JUSTIFIED, df::WHITE);
        sprite->draw(i, center);
        DM.swapBuffers();
        clock.sleep(200);
    }
    
    sprite = RM.getSprite("bullet");
    for (int i = 0; i < sprite->getFrameCount(); i++) {
        DM.drawString(df::Vector(0, 0), "Testing Resource Manager loading sprite bullet...", df::LEFT_JUSTIFIED, df::WHITE);
        sprite->draw(i, center);
        DM.swapBuffers();
        clock.sleep(200);
    }

    sprite = RM.getSprite("explosion");
    for (int i = 0; i < sprite->getFrameCount(); i++) {
        DM.drawString(df::Vector(0, 0), "Testing Resource Manager loading sprite explosion...", df::LEFT_JUSTIFIED, df::WHITE);
        sprite->draw(i, center);
        DM.swapBuffers();
        clock.sleep(200);
    }

    sprite = RM.getSprite("gameover");
    for (int i = 0; i < sprite->getFrameCount(); i++) {
        DM.drawString(df::Vector(0, 0), "Testing Resource Manager loading sprite gameover...", df::LEFT_JUSTIFIED, df::WHITE);
        sprite->draw(i, center);
        DM.swapBuffers();
        clock.sleep(200);
    }

    sprite = RM.getSprite("gamestart");
    for (int i = 0; i < sprite->getFrameCount(); i++) {
        DM.drawString(df::Vector(0, 0), "Testing Resource Manager loading sprite gamestart...", df::LEFT_JUSTIFIED, df::WHITE);
        sprite->draw(i, center);
        DM.swapBuffers();
        clock.sleep(200);
    }

    sprite = RM.getSprite("ship");
    for (int i = 0; i < sprite->getFrameCount(); i++) {
        DM.drawString(df::Vector(0, 0), "Testing Resource Manager loading sprite ship...", df::LEFT_JUSTIFIED, df::WHITE);
        sprite->draw(i, center);
        DM.swapBuffers();
        clock.sleep(200);
    }

    //Test loads that are formatted wrong
    assert(RM.loadSprite("sprites/wrong-ship-spr.txt", "ship2") == -1);

    //Test loading past max count
    for (int i = 0; i < df::MAX_SPRITES - 6; i++) {
        assert(RM.loadSprite("sprites/ship-spr.txt", "ship") == 0);
    }
    assert(RM.loadSprite("sprites/ship-spr.txt", "ship") == -1);

    //Test unloading Sprites succesfully
    assert(RM.unloadSprite("bullet") == 0);
    assert(RM.getSprite("bullet") == NULL);

    //Test unloading Sprites unsuccesfully
    assert(RM.unloadSprite("I don't exist") == -1);

    //Test shutting down
    RM.shutDown();
    assert(RM.getSprite("saucer") == NULL);

    /*
    For the diplay portion of the test, you'll see various Saucer Shooter sprites loaded 
    and succesfully played from start to end once.
    The log should look like this:

    LogManager::startUp() - LM was started
    LogManager::setFlush() - Flush turned on.
    ResourceManager::startUp() - RM was started
    ResourceManager::loadSprite - Loaded Sprite in 'sprites/bullet-spr.txt' with label 'bullet' succesfully
    ResourceManager::loadSprite - Loaded Sprite in 'sprites/explosion-spr.txt' with label 'explosion' succesfully
    ResourceManager::loadSprite - Loaded Sprite in 'sprites/gameover-spr.txt' with label 'gameover' succesfully
    ResourceManager::loadSprite - Loaded Sprite in 'sprites/gamestart-spr.txt' with label 'gamestart' succesfully
    ResourceManager::loadSprite - Loaded Sprite in 'sprites/saucer-spr.txt' with label 'saucer' succesfully
    ResourceManager::loadSprite - Loaded Sprite in 'sprites/ship-spr.txt' with label 'ship' succesfully
    ResourceManager::loadSprite - Failed to open file 'idontexist.txt'
    DisplayManager::startUp() - DM was started up
    ResourceManager::loadSprite - Couldn't identify color 'blert' in 'sprites/wrong-ship-spr.txt'
    ResourceManager::loadSprite - Loaded Sprite in 'sprites/ship-spr.txt' with label 'ship' succesfully
    ResourceManager::loadSprite - Loaded Sprite in 'sprites/ship-spr.txt' with label 'ship' succesfully
    ResourceManager::loadSprite - Loaded Sprite in 'sprites/ship-spr.txt' with label 'ship' succesfully
    //...
    //... (loadSprite called many times to fill to max)
    ResourceManager::loadSprite - Reached max sprite count!
    ResourceManager::unloadSprite - Unloaded Sprite with label 'bullet' succesfully
    ResourceManager::unloadSprite - Couldn't find Sprite with label 'I don't exist' to unload
    ResourceManager::shutDown() - RM was shut down
    */
}

//Just a regular object used for testing various sprites and animations in the game loop
class AnimationObject : public df::Object {
public:
    AnimationObject() {
        setType("Animation Object");
        setPosition(df::Vector(DM.getHorizontal() / 2, DM.getVertical() / 2));
    }

    AnimationObject(df::Vector pos) {
        setType("Animation Object");
        setPosition(pos);
    }
};

//Tests that Animation class attached to objects works in game loop
void animationTest() {
    //Start stuff up
    GM.startUp();
    RM.startUp();
    LM.setFlush();
    //Load our sprites
    assert(RM.loadSprite("sprites/bullet-spr.txt", "bullet") == 0);
    assert(RM.loadSprite("sprites/explosion-spr.txt", "explosion") == 0);
    assert(RM.loadSprite("sprites/gameover-spr.txt", "gameover") == 0);
    assert(RM.loadSprite("sprites/gamestart-spr.txt", "gamestart") == 0);
    assert(RM.loadSprite("sprites/saucer-spr.txt", "saucer") == 0);
    assert(RM.loadSprite("sprites/ship-spr.txt", "ship") == 0);
    assert(RM.loadSprite("sprites/frozensaucer-spr.txt", "frozensaucer") == 0);
    
    //Make Objects and attach animations with sprites
    AnimationObject* p = new AnimationObject(df::Vector(5, 10));
    df::Animation a;
    a.setSprite(RM.getSprite("bullet"));
    p->setAnimation(a);

    p = new AnimationObject(df::Vector(10, 10));
    a.setSprite(RM.getSprite("explosion"));
    p->setAnimation(a);

    p = new AnimationObject(df::Vector(30, 5));
    a.setSprite(RM.getSprite("gameover"));
    p->setAnimation(a);

    p = new AnimationObject(df::Vector(40, 20));
    a.setSprite(RM.getSprite("gamestart"));
    p->setAnimation(a);

    p = new AnimationObject(df::Vector(20, 10));
    a.setSprite(RM.getSprite("saucer"));
    p->setAnimation(a);

    p = new AnimationObject(df::Vector(30, 10));
    a.setSprite(RM.getSprite("ship"));
    p->setAnimation(a);

    p = new AnimationObject(df::Vector(40, 10));
    a.setSprite(RM.getSprite("frozensaucer"));
    p->setAnimation(a);

    //Run game
    GM.run();

    /*
    To see if this test succeeded, compare how each sprite animates with Saucer Shooter
    If they're the same, then success, since they are using the same files.
    The cyan saucer on the far right should not be animated as its slowdown is set to -1.
    */
}

//Tests that Box attributes can be get and set
void boxClassTest() {
    //Constructors
    df::Box b1;
    df::Box b2(df::Vector(2, 2), 2, 2);

    //Get corner
    assert(b1.getCorner() == df::Vector());
    assert(b2.getCorner() == df::Vector(2, 2));

    //Set corner
    b1.setCorner(df::Vector(2, 2));
    assert(b1.getCorner() == df::Vector(2, 2));

    //Get horizontal
    assert(b1.getHorizontal() == 0);
    assert(b2.getHorizontal() == 2);

    //Set horizontal
    b1.setHorizontal(2);
    assert(b1.getHorizontal() == 2);

    //Get vertical
    assert(b1.getVertical() == 0);
    assert(b2.getVertical() == 2);

    //Set vertical
    b1.setVertical(2);
    assert(b1.getVertical() == 2);

    //Boxes should be equal now
    assert(b1.getCorner() == b2.getCorner());
    assert(b1.getHorizontal() == b2.getHorizontal());
    assert(b1.getVertical() == b2.getVertical());
}

//Tests the boxIntersectsBox() method from utility.h
void boxIntersectsBoxTest() {
    //Case 1: partial intersection
    df::Box b1(df::Vector(0, 0), 4, 2);
    df::Box b2(df::Vector(-1, -3), 3, 4);
    assert(df::boxIntersectsBox(b1, b2) == true);

    //Case 2: going through middle
    df::Box b3(df::Vector(0, 0), 4, 2);
    df::Box b4(df::Vector(1, -2), 2, 6);
    assert(df::boxIntersectsBox(b3, b4) == true);

    //Case 3: One inside the other
    df::Box b5(df::Vector(0, 0), 4, 2);
    df::Box b6(df::Vector(-1, -1), 6, 4);
    assert(df::boxIntersectsBox(b5, b6) == true);

    //Case 4: Edges touching
    df::Box b7(df::Vector(0, 0), 4, 2);
    df::Box b8(df::Vector(4, 0), 4, 2);
    assert(df::boxIntersectsBox(b7, b8) == true);

    //Case 5: not intersecting
    df::Box b9(df::Vector(0, 0), 4, 2);
    df::Box b10(df::Vector(5, 0), 4, 2);
    assert(df::boxIntersectsBox(b9, b10) == false);
}

class MovingObject : public df::Object {
public:
    MovingObject(df::Vector pos, df::Vector vel, df::Solidness solid) {
        setType("MovingObject");
        setPosition(pos);
        setVelocity(vel);
        setSolidness(solid);
    }
};

void boxCollisionsTest() {
    //Start stuff up
    GM.startUp();
    RM.startUp();
    LM.setFlush();
    //Load our sprites
    assert(RM.loadSprite("sprites/saucer-spr.txt", "saucer") == 0);
    assert(RM.loadSprite("sprites/ship-spr.txt", "ship") == 0);
    assert(RM.loadSprite("sprites/bullet-spr.txt", "bullet") == 0);

    MovingObject* p = new MovingObject(df::Vector(5, 10), df::Vector(1, 0), df::HARD);
    df::Animation a;
    a.setSprite(RM.getSprite("saucer"));
    p->setAnimation(a);
    p->setDrawBox();

    p = new MovingObject(df::Vector(20, 12), df::Vector(0, 0), df::HARD);
    a.setSprite(RM.getSprite("saucer"));
    p->setAnimation(a);
    p->setDrawBox();

    p = new MovingObject(df::Vector(0, 20), df::Vector(1, 0), df::HARD);
    a.setSprite(RM.getSprite("ship"));
    p->setAnimation(a);
    p->setDrawBox();

    p = new MovingObject(df::Vector(40, 20), df::Vector(-1, 0), df::HARD);
    a.setSprite(RM.getSprite("bullet"));
    p->setAnimation(a);
    p->setDrawBox();

    GM.run();
}

//Gets and plays a sound from the RM when an assigned key is pressed
class SoundPlayer : public df::Object {
private:
        std::string m_text;
        df::Keyboard::Key m_key;
        std::string m_sound_label;
public:
    SoundPlayer(df::Vector pos, std::string text, std::string label, df::Keyboard::Key key) {
        setType("SoundPlayer");
        setPosition(pos);
        m_text = text;
        m_key = key;
        m_sound_label = label;
    }

    int eventHandler(const df::Event* p_e) {
        if (p_e->getType() == df::KEYBOARD_EVENT) {
            const df::EventKeyboard* p_kbd_e = dynamic_cast<const df::EventKeyboard*>(p_e);
            if (p_kbd_e->getKey() == m_key) {
                RM.getSound(m_sound_label)->play();
                return 1;
            }
        }
        return 0;
    }

    int draw() {
        DM.drawString(getPosition(), "Plays %s" + m_text, df::LEFT_JUSTIFIED, df::WHITE);
        return 1;
    }
};

//Gets and plays music from the RM when an assigned key is pressed
//Pauses when pressed again
class MusicPlayer : public df::Object {
private:
    std::string m_text;
    df::Keyboard::Key m_key;
    std::string m_music_label;
    bool playing;
    bool cooldown; //cooldown before key press is read again
public:
    MusicPlayer(df::Vector pos, std::string text, std::string label, df::Keyboard::Key key) {
        setType("MusicPlayer");
        setPosition(pos);
        m_text = text;
        m_key = key;
        m_music_label = label;
        playing = false;
        cooldown = false;
    }

    int eventHandler(const df::Event* p_e) {
        if (p_e->getType() == df::KEYBOARD_EVENT) {
            const df::EventKeyboard* p_kbd_e = dynamic_cast<const df::EventKeyboard*>(p_e);
            if (p_kbd_e->getKey() == m_key) {
                if (playing && cooldown == false) {
                    playing = false;
                    cooldown = true;
                    RM.getMusic(m_music_label)->pause();
                    return 1;
                }
                else if (cooldown == false) {
                    RM.getMusic(m_music_label)->play();
                    playing = true;
                    cooldown = true;
                    return 1;
                }
            }
        }
        else if (p_e->getType() == df::STEP_EVENT) {
            static int cooldownCounter = 20;
            if (cooldown) {
                cooldownCounter--;
                if (cooldownCounter <= 0) {
                    cooldown = false;
                    cooldownCounter = 20;
                }
            }
        }
        return 0;
    }

    int draw() {
        DM.drawString(getPosition(), m_text, df::LEFT_JUSTIFIED, df::WHITE);
        return 1;
    }
};

//Tests music and sounds with input
//Check log
void musicAndSoundTest() {
    RM.startUp();
    GM.startUp();
    LM.setFlush();
    
    //Test loading music and sounds, including ones that fails
    assert(RM.loadMusic("sounds/start-music.wav", "start-music") == 0);
    assert(RM.loadMusic("sounds/music-no-exist.wav", "no-music") == -1);
    assert(RM.loadSound("sounds/explode.wav", "explode") == 0);
    assert(RM.loadSound("sounds/fire.wav", "fire") == 0);
    assert(RM.loadSound("sounds/nuke.wav", "nuke") == 0);
    assert(RM.loadSound("sounds/game-over.wav", "game-over") == 0);
    assert(RM.loadSound("sounds/idontexist.wav", "doesntwork") == -1);

    //Test playing/pausing music and playing sounds in game loop
    new MusicPlayer(df::Vector(0, 10), "Key A plays start-music (looping)", "start-music", df::Keyboard::Key::A);
    new SoundPlayer(df::Vector(0, 12), "Key S plays explode", "explode", df::Keyboard::Key::S);
    new SoundPlayer(df::Vector(0, 14), "Key D plays fire", "fire", df::Keyboard::Key::D);
    new SoundPlayer(df::Vector(0, 16), "Key F plays nuke", "nuke", df::Keyboard::Key::F);
    new SoundPlayer(df::Vector(0, 18), "Key G plays game-over", "game-over", df::Keyboard::Key::G);
    GM.run();

    //Test filling arrays to max
    for (int i = 0; i < 127; i++) {
        assert(RM.loadMusic("sounds/start-music.wav", "start-music") == 0);
    }
    assert(RM.loadMusic("sounds/start-music.wav", "start-music") == -1);
    for (int i = 0; i < 124; i++) {
        assert(RM.loadSound("sounds/explode.wav", "explode") == 0);
    }
    assert(RM.loadSound("sounds/explode.wav", "explode") == -1);

    //Test unloading succesfully and unsuccesfully
    assert(RM.unloadMusic("start-music") == 0);
    assert(RM.unloadMusic("no-music") == -1);
    assert(RM.unloadSound("explode") == 0);
    assert(RM.unloadSound("fire") == 0);
    assert(RM.unloadSound("nuke") == 0);
    assert(RM.unloadSound("game-over") == 0);
    assert(RM.unloadSound("doesntwork") == -1);

    /*
    Pressing the keys indicated should play the sounds. Music can be paused if key pressed again.
    Log should look like this:
    LogManager::startUp() - LM was started
    WorldManager::startUp() - WM was started up
    DisplayManager::startUp() - DM was started up
    InputManager::startUp() - IM was started up
    ResourceManager::startUp() - RM was started
    GameManager::startUp() - GM was started up
    LogManager::setFlush() - Flush turned on.
    ResourceManager::loadMusic - Loaded music with label 'start-music' from file 'sounds/start-music.wav' succesfully
    ResourceManager::loadMusic - Unable to load music 'no-music' from file 'sounds/music-no-exist.wav'
    ResourceManager::loadSound - Loaded sound with label 'explode' in 'sounds/explode.wav' succesfully
    ResourceManager::loadSound - Loaded sound with label 'fire' in 'sounds/fire.wav' succesfully
    ResourceManager::loadSound - Loaded sound with label 'nuke' in 'sounds/nuke.wav' succesfully
    ResourceManager::loadSound - Loaded sound with label 'game-over' in 'sounds/game-over.wav' succesfully
    ResourceManager::loadSound - Unable to load sound 'doesntwork' from file 'sounds/idontexist.wav'
    //LOADING MUSIC A BUNCH OF TIMES
    ResourceManager::loadMusic - Music array full!
    //LOADING SOUND A BUNCH OF TIMES
    ResourceManager::loadSound - Sound array full!
    ResourceManager::unloadMusic - Unloaded music with label start-music succesfully
    ResourceManager::unloadMusic - Unable to unload music no-music
    ResourceManager::unloadSound - Unloaded sound with label explode succesfully
    ResourceManager::unloadSound - Unloaded sound with label fire succesfully
    ResourceManager::unloadSound - Unloaded sound with label nuke succesfully
    ResourceManager::unloadSound - Unloaded sound with label game-over succesfully
    ResourceManager::unloadSound - Unable to unload sound doesntwork
    LogManager::shutDown() - LM was shutdown
    */
}