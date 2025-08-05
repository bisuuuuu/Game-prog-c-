#include<SFML/Graphics.hpp>
#include<sstream>
using namespace sf;
using namespace std;
int main(){
    VideoMode vm(1920,1080);
    RenderWindow window(vm, "timber", Style::Fullscreen);
    Texture textureBackground;
    textureBackground.loadFromFile("graphics/background.png");

    Sprite spriteBackground;
    spriteBackground.setTexture(textureBackground);
    spriteBackground.setPosition(0,0);
  
    Texture textureTree;
    textureTree.loadFromFile("graphics/tree.png");

    Sprite spriteTree;
    spriteTree.setTexture(textureTree);
    spriteTree.setPosition(810,0);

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
    spriteCloud1.setTexture(textureCloud);
    spriteCloud1.setPosition(0,0);


    Sprite spriteCloud2;
    spriteCloud2.setTexture(textureCloud);
    spriteCloud2.setPosition(0,250);


    Sprite spriteCloud3;
    spriteCloud3.setTexture(textureCloud);
    spriteCloud3.setPosition(0,500);

    bool paused=true;
    int score=0;
    Font font;
    font.loadFromFile("fonts/KOMIKAP_.ttf");
    
    Text messagetext;
    Text scoretext;
    messagetext.setFont(font);
    scoretext.setFont(font);

    messagetext.setString("press enter to start");
    scoretext.setString("score = 0");


    messagetext.setCharacterSize(76);
    scoretext.setCharacterSize(30);


    messagetext.setFillColor(Color::Red);
    scoretext.setFillColor(Color::White);

   

	scoretext.setPosition(20, 20);


FloatRect textRect=messagetext.getLocalBounds();
messagetext.setOrigin(textRect.left+textRect.width/2.0f,textRect.top +
    textRect.height / 2.0f);
    messagetext.setPosition(1920/2.0f,1080/2.0f);



bool cloud1Active=false;
bool cloud2Active=false;
bool cloud3Active=false;
 

float cloud1speed=0;
float cloud2speed=0;
float cloud3speed=0;

Clock clock;

// Time bar
RectangleShape timeBar;
float timeBarStartWidth = 400;
float timeBarHeight = 80;
timeBar.setSize(Vector2f(timeBarStartWidth, timeBarHeight));
timeBar.setFillColor(Color::Red);
timeBar.setPosition((1920 / 2) - timeBarStartWidth / 2, 980);
Time gameTimeTotal;
float timeRemaining = 6.0f;
float timeBarWidthPerSecond = timeBarStartWidth / timeRemaining;

    while(window.isOpen()){
        if(Keyboard::isKeyPressed(Keyboard::Escape)){
            window.close(); 
        }
        if (paused && Keyboard::isKeyPressed(Keyboard::Return))
{
    paused = false;
    score = 0;
    timeRemaining = 6;
    // Reset things if needed (like bee position, etc.)
}



        Time dt=clock.restart();

         timeRemaining -= dt.asSeconds();
    // size up the time bar
    timeBar.setSize(Vector2f(timeBarWidthPerSecond *
        timeRemaining, timeBarHeight));


        if (timeRemaining<= 0.0f) {
            // Pause the game
            paused = true;
            // Change the message shown to the player
            messagetext.setString("Out of time!!");
            //Reposition the text based on its new size
            FloatRect textRect = messagetext.getLocalBounds();
            messagetext.setOrigin(textRect.left +
                textRect.width / 2.0f,
                textRect.top +
                textRect.height / 2.0f);
            messagetext.setPosition(1920 / 2.0f, 1080 / 2.0f);
         }

if(!beeActive){
    srand((int)time(0));
    beeSpeed=(rand()%200)+200;
    srand((int)time(0)*10);
   float height=(rand()%1350)+500;
   spriteBee.setPosition(2000,height);
   beeActive=true;
}else{
    spriteBee.setPosition(spriteBee.getPosition().x-beeSpeed*dt.asSeconds(),spriteBee.getPosition().y);
    if(spriteBee.getPosition().x<-100){
        beeActive=false;
    }

}



if(!cloud1Active){
    srand((int)time(0));
    cloud1speed=(rand()%200);
    float height=(rand()%300)-150;
    spriteCloud1.setPosition(-200,height);
    cloud1Active=true;



    
}else{
    spriteCloud1.setPosition(spriteCloud1.getPosition().x-cloud1speed*dt.asSeconds(),spriteCloud1.getPosition().y);
    if(spriteCloud1.getPosition().x>1920){
        cloud1Active=false;
    }
}



if(!cloud2Active){

	// How fast is the cloud
    srand((int)time(0) * 20);
    cloud2speed = (rand() % 200);

    // How high is the cloud
    srand((int)time(0) * 20);
    float height = (rand() % 300) - 150;
    spriteCloud2.setPosition(-200, height);
    cloud2Active = true;


    
}else{
    spriteCloud2.setPosition(spriteCloud2.getPosition().x-cloud2speed*dt.asSeconds(),spriteCloud2.getPosition().y);
    if(spriteCloud2.getPosition().x>1920){
        cloud2Active=false;
    }
}


if(!cloud3Active){

	// How fast is the cloud
    srand((int)time(0) * 20);
    cloud3speed = (rand() % 200);

    // How high is the cloud
    srand((int)time(0) * 20);
    float height = (rand() % 300) - 150;
    spriteCloud3.setPosition(-200, height);
    cloud3Active = true;


    
}else{
    spriteCloud3.setPosition(spriteCloud3.getPosition().x-cloud3speed*dt.asSeconds(),spriteCloud3.getPosition().y);
    if(spriteCloud3.getPosition().x>1920){
        cloud3Active=false;
    }
}
stringstream ss;
ss<<"score=  "<<score;
scoretext.setString(ss.str());


        
        window.clear();
        window.draw(spriteBackground);
        window.draw(spriteTree);
        window.draw(spriteBee);
        window.draw(spriteCloud1);
        window.draw(timeBar);
        window.draw(spriteCloud2);
        window.draw(spriteCloud3);
        window.draw(scoretext);
        if (paused)
        {
           // Draw our message
           window.draw(messagetext);
        }
        window.display();
    
    }
    return 0;
   
}
