#include<SFML/Graphics.hpp>
#include<iostream>
#include<sstream>
#include<SFML/Audio.hpp>
using namespace sf;
using namespace std;

// Create the sound buffers
SoundBuffer chopBuffer;
chopBuffer.loadFromFile("sound/chop.wav");

SoundBuffer deathBuffer;
deathBuffer.loadFromFile("sound/death.wav");

// Create the sound objects
Sound chop;
chop.setBuffer(chopBuffer);

Sound death;
death.setBuffer(deathBuffer);

void updateBranches(int seed);
const int NUM_BRANCHES=6;
Sprite branches[NUM_BRANCHES];

soundBuffer deathBuffer;
deathBuffer.loadFromFile("sound/death.wav");

sound death;
death.setBuffer(deathBuffer);

enum class side{LEFT , RIGHT , NONE};
side branchPosition[NUM_BRANCHES];

int main(){
VideoMode vm(1920,1080);
RenderWindow window(vm,"timber!! ",Style::Fullscreen);




Texture textureBranch;
textureBranch.loadFromFile("graphics/branch.png");
for(int i=0;i<NUM_BRANCHES;i++){
    branches[i].setTexture(textureBranch);
    branches[i].setPosition(-2000,-2000);
    branches[i].setOrigin(220,20);
}

Texture texturePlayer;
texturePlayer.loadFromFile("graphics/player.png");
Sprite spritePlayer;
spritePlayer.setTexture(texturePlayer);
spritePlayer.setPosition(650,700);

side playerSide=side::LEFT;

Texture textureRip;
textureRip.loadFromFile("graphics/rip.png");
Sprite spriteRip;
spriteRip.setTexture(textureRip);
spriteRip.setPosition(500,700);


Texture textureAxe;
textureAxe.loadFromFile("graphics/axe.png");
Sprite spriteAxe;
spriteAxe.setTexture(textureAxe);
spriteAxe.setPosition(700,830);
float const AXE_POSITION_LEFT=700;
float const AXE_POSITION_RIGHT=1305;

Texture textureLog;
textureLog.loadFromFile("graphics/log.png");
Sprite spriteLog;
spriteLog.setTexture(textureLog);
spriteLog.setPosition(810,720);

bool logActive=false;
float logSpeedX=1000;
float logSpeedY=-1500;






Texture textureBackground;
textureBackground.loadFromFile("graphics/background.png");
Sprite spriteBackground;
spriteBackground.setTexture(textureBackground);
spriteBackground.setPosition(0,0);

Texture textureTree;
textureTree.loadFromFile("graphics/tree.png");
Sprite spriteTree;
spriteTree.setTexture(textureTree);
spriteTree.setPosition(960,540);

Texture textureBee;
textureBee.loadFromFile("graphics/bee.png");
Sprite spriteBee;
spriteBee.setTexture(textureBee);
spriteBee.setPosition(0,1000);
bool beeActive=false;
float beeSpeed=0.0f;

Texture textureCloud;
textureCloud.loadFromFile("graphics/cloud.png");
Sprite spriteCloud1;
Sprite spriteCloud2;
spriteCloud1.setTexture(textureCloud);
spriteCloud2.setTexture(textureCloud);
spriteCloud1.setPosition(0,200);
spriteCloud2.setPosition(0,500);
bool cloud1Active=false;
bool cloud2Active=false;
float cloud1Speed=0;
float cloud2Speed=0;

Clock clock;

RectangleShape timeBar;
float timeBarStartWidth=400;
float timeBarHeight=80;
timeBar.setSize(Vector2f(timeBarStartWidth,timeBarHeight));
timeBar.setPosition((1920/2)-timeBarStartWidth/2,980);
timeBar.setFillColor(Color::Red);
Time gameTimeTotal;
float timeRemaining=6.0f;
float timeBarWidthPerSecond=timeBarStartWidth/timeRemaining;


bool paused=true;
int score=0;
Font font;
font.loadFromFile("fonts/KOMIKAP_.ttf");

Text messageText;
Text scoreText;

messageText.setFont(font);
scoreText.setFont(font);

messageText.setString("enter to play");
scoreText.setString("score =0");

messageText.setCharacterSize(60);
scoreText.setCharacterSize(60);

messageText.setFillColor(Color::White);
scoreText.setFillColor(Color::Red);


FloatRect TextRect=messageText.getLocalBounds();
messageText.setOrigin(
    TextRect.left+TextRect.width/2.0f,TextRect.top+TextRect.height/2.0f);
    messageText.setPosition(1920/2.0f,1080/2.0f);
    scoreText.setPosition(20,20);

    bool acceptInput=false;

while(window.isOpen()){

    Event event;
    while(window.pollEvent(event)){
        if(event.type==Event::KeyReleased  && !paused){
            acceptInput=true;
            spriteAxe.setPosition(2000,spriteAxe.getPosition().y);

        }
    }
   
    if(Keyboard::isKeyPressed(Keyboard::Escape)){
        window.close();
    }
    if(Keyboard::isKeyPressed(Keyboard::Return)){
       paused=false;
       score=0;
       timeRemaining=6;
    }
    for(int i=0;i<NUM_BRANCHES;i++){
        branchPosition[i]=side::NONE;
        spriteRip.setPosition(600,2000);
        spritePlayer.setPosition(400,720);
        acceptInput=true;
    }
    if(acceptInput){
        if(Keyboard::isKeyPressed(Keyboard::Right)){
            playerSide=side::RIGHT;
            score++;
            timeRemaining=timeRemaining+(2/score)+.15;
            spriteAxe.setPosition(AXE_POSITION_RIGHT,spriteAxe.getPosition().y);
            spritePlayer.setPosition(1220,720);
            updateBranches(score);
            spriteLog.setPosition(810,720);
            logSpeedX=-5000;
            logActive=true;
            bool acceptInput=false;

        }
    }

chop.play();
    if(acceptInput){
        if(Keyboard::isKeyPressed(Keyboard::Left)){
            playerSide=side::LEFT;
            score++;
            timeRemaining=timeRemaining+(2/score)+.15;
            spriteAxe.setPosition(AXE_POSITION_LEFT,spriteAxe.getPosition().x);
            spritePlayer.setPosition(1220,720);
            updateBranches(score);
            spriteLog.setPosition(810,720);
            logSpeedX=5000;
            logActive=true;
            bool acceptInput=false;

        }
    }


    Time dt = clock.restart();
     timeRemaining-=dt.asSeconds();
     timeBar.setSize(Vector2f(timeBarWidthPerSecond*timeRemaining,timeBarHeight));
    
     if(timeRemaining<0.0f){
        paused=true;
        messageText.setString("out of time baby");
        FloatRect TextRect=messageText.getLocalBounds();
        messageText.setOrigin(TextRect.left+TextRect.width/2.0f,TextRect.top+TextRect.height/2.0f);
        messageText.setPosition(1920/2.0f,1080/2.0f);
     }
    if(!beeActive){
        srand((int)time(0));
        beeSpeed=(rand()%200)+200;
        float height=(rand()%500)+500;
        spriteBee.setPosition(2000,height);
        beeActive=true;
    }else{
        spriteBee.setPosition(spriteBee.getPosition().x-(beeSpeed * dt.asSeconds()),spriteBee.getPosition().y);
        if(spriteBee.getPosition().x<-100){
            beeActive=false;
        }
    }

    if(!cloud1Active){
        srand((int)time(0));
        cloud1Speed=(rand()%200);
        float height=(rand()%350)-150;
        spriteCloud1.setPosition(-200,height);
        cloud1Active=true;
    }else{
        spriteCloud1.setPosition(spriteCloud1.getPosition().x-cloud1Speed*dt.asSeconds(),spriteCloud1.getPosition().y);
        if(spriteCloud1.getPosition().x>1920){
            cloud1Active=false;
        }
    }


if(!cloud2Active){
    srand((int)time(0));
    cloud2Speed=(rand()%200);
    float height=(rand()%300)-150;
    spriteCloud2.setPosition(-200,height);
    cloud2Active=true;
}else{
    spriteCloud2.setPosition(spriteCloud2.getPosition().x-cloud2Speed*dt.asSeconds(),spriteCloud2.getPosition().y);
    if(spriteCloud2.getPosition().x>1920){
        cloud2Active=false;
    }
}

stringstream ss;
ss<<"score="<<score;
scoreText.setString(ss.str());
//score++;


//update the branch
for (int i = 0; i < NUM_BRANCHES; i++) {
    float height = i * 150;

    if (branchPosition[i] == side::LEFT) {
        branches[i].setPosition(610, height);
        branches[i].setRotation(180);
    }
    else if (branchPosition[i] == side::RIGHT) {
        branches[i].setPosition(1330, height);
        branches[i].setRotation(0);
    }
    else {
        branches[i].setPosition(3000, height);
    }
}

if(logActive){
    spriteLog.setPosition(spriteLog.getPosition().x+(logSpeedX*dt.asSeconds()),spriteLog.getPosition().y+(logSpeedY*dt.asSeconds()));
    if(spriteLog.getPosition().x<-100 || spriteLog.getPosition().x>2000){
        logActive=false;
        spriteLog.setPosition(810,720);
    }
}
if(branchPosition[5]==playerSide){
    paused=true;
    acceptInput=false;
    spritePlayer.setPosition(2000,30);
    spriteRip.setPosition(700,432);
    messageText.setString("dead");
    FloatRect TextRect=messageText.getLocalBounds();
    messageText.setOrigin(TextRect.left+TextRect.width/2.0f,TextRect.top+TextRect.height/2.0f);
    messageText.setPosition(1920/2.0f,1080/2.0f);

}


updateBranches(1);
updateBranches(2);
updateBranches(3);
updateBranches(4);
updateBranches(5);

    window.clear();
    window.draw(spriteBackground);
    window.draw(spriteTree);
    window.draw(spriteBee);
    window.draw(spriteCloud1);
    window.draw(spriteCloud2);
    window.draw(scoreText);
    window.draw(timeBar);
    window.draw(spritePlayer);
    window.draw(spriteRip);
    window.draw(spriteAxe);
    window.draw(spriteLog);
    if(paused){
        window.draw(messageText);
    }
    for(int i=0;i<NUM_BRANCHES;i++){
        window.draw(branches[i]);
    }
    window.display();
    
}
return 0;
}

// Function definition
void updateBranches(int seed)
{
	// Move all the branches down one place
	for (int j = NUM_BRANCHES - 1; j > 0; j--) {
		branchPosition[j] = branchPosition[j - 1];
	}

	// Spawn a new branch at position 0
	// LEFT, RIGHT or NONE
	srand((int)time(0) + seed);
	int r = (rand() % 5);

	switch (r) {
	case 0:
		branchPosition[0] = side::LEFT;
		break;

	case 1:
		branchPosition[0] = side::RIGHT;
		break;

	default:
		branchPosition[0] = side::NONE;
		break;
	}


}
