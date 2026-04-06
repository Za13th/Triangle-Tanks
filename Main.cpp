#include "SFML/Graphics.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map> 
#include <conio.h>

sf::Keyboard::Key Up=sf::Keyboard::Key::W;
sf::Keyboard::Key Down=sf::Keyboard::Key::S;
sf::Keyboard::Key Left=sf::Keyboard::Key::A;
sf::Keyboard::Key Right=sf::Keyboard::Key::D;
sf::Keyboard::Key Shoot=sf::Keyboard::Key::Space;
sf::Keyboard::Key Use=sf::Keyboard::Key::E;



class Item
{

  protected:
      sf::CircleShape sprite;
      int posX;
      int posY;
      std::string type;
      int onscreen;
   public:
      Item()=default;

      Item(int x, int y)
      {
      this->posX=x;
      this->posY=y;
      this->sprite=sf::CircleShape(40,6);
      this->sprite.setPosition(x*84+42,y*84+46);
      this->sprite.setOrigin(40,40);
      this->onscreen=0;
      }

      void updatePos()
      {
         this->posX=int (this->sprite.getPosition().x + 2)/ 84;
         this->posY=int (this->sprite.getPosition().y + 6)/ 84;
      }

      sf::Color getColor()
      {return this->sprite.getFillColor();}
      std::string getType()
      {
         return this->type;
      }

      sf::Vector2f getPosition()
      {
         return sf::Vector2f(this->sprite.getPosition().x,this->sprite.getPosition().y);
      }

      sf::Vector2f getXY()
      {
         return sf::Vector2f(this->posX,this->posY);
      }

      void reposition(int x, int y)
      {
      this->posX=x;
      this->posY=y;
      this->sprite.setPosition(x*84,y*84+4);
      this->updatePos();
      }

      void setVisible(int b)
      {
         this->onscreen=b;
      }
      
      int getVisible()
      {return onscreen;}

      void draw(sf::RenderWindow* window)
      {
         window->draw(this->sprite);
      }
};

class Invincible: public Item
{
   public:
   Invincible(int x, int y):Item(x,y)
   {
      this->type="Invincible";
      this->sprite.setFillColor(sf::Color::White);
   }
};

class Mine: public Item
{
   public:
   Mine(int x, int y):Item(x,y)
   {
      this->type="Mine";
      this->sprite.setFillColor(sf::Color::Yellow);
   }
};

class Chaos: public Item
{
   public:
   Chaos(int x, int y):Item(x,y)
   {
      this->type="Chaos";
      this->sprite.setFillColor(sf::Color::Black);
   }
};

class Tank
{
  protected:
      std::string itemSlot;
      sf::CircleShape sprite;
      int posX;
      int posY;
      sf::Vector2f spawnPoint;
   public:
      Tank()=default;

      Tank(int x, int y)
      {
      this->itemSlot="Empty";
      this->posX=x;
      this->posY=y;
      this->sprite=sf::CircleShape(40,3);
      this->sprite.setPosition(x*84+42,y*84+46);
      this->sprite.setOrigin(40,40);
      this->spawnPoint=this->sprite.getPosition();
      }

      void setItem(std::string item)
      {
         this->itemSlot=item;
      }

      std::string useItem()
      {
         std::string item=this->itemSlot;
         this->itemSlot="Empty";
         return item;
      }

      void unmove(int x, int y)
      {
         if (this->getRotation()==0)
         this->sprite.setPosition(this->getPosition().x, (y+1)*84+42);
         else if (this->getRotation()==90)
         this->sprite.setPosition(x*84-42, this->sprite.getPosition().y);
         else if (this->getRotation()==180)
         this->sprite.setPosition(this->getPosition().x, y*84-42);
         else if (this->getRotation()==270)
         this->sprite.setPosition((x+1)*84+42, this->sprite.getPosition().y);
 
      }


      void updatePos()
      {
         this->posX=int (this->sprite.getPosition().x + 2)/ 84;
         this->posY=int (this->sprite.getPosition().y + 6)/ 84;
      }

      float getRotation()
      {
         return this->sprite.getRotation();
      }

      sf::Vector2f getPosition()
      {
         return sf::Vector2f(this->sprite.getPosition().x,this->sprite.getPosition().y);
      }

      sf::Vector2f getXY()
      {
         return sf::Vector2f(this->posX,this->posY);
      }

      sf::Color getColor()
      {
         return this->sprite.getFillColor();
      }

      void draw(sf::RenderWindow* window)
      {
         window->draw(this->sprite);
      }

      void respawn()
      {
         this->sprite.setPosition(this->spawnPoint);
      }
};

class TankP: public Tank
{


   public:

      TankP()=default;

      TankP(int x, int y):Tank(x,y)
      {this->sprite.setFillColor(sf::Color::Blue);}
      
      void move()
      {
         if(sf::Keyboard::isKeyPressed(Left) && this->sprite.getPosition().x-2 > 42)
         {
            this->sprite.setPosition(this->sprite.getPosition().x - 4, this->sprite.getPosition().y);
            this->sprite.setRotation(270); 
            
         }
         else if(sf::Keyboard::isKeyPressed(Right) && this->sprite.getPosition().x+2 < 9*84+42)
         {
            this->sprite.setPosition(this->sprite.getPosition().x + 4, this->sprite.getPosition().y);
            this->sprite.setRotation(90);
            
         }
         else if(sf::Keyboard::isKeyPressed(Up) && this->sprite.getPosition().y-2 > 46)
         {
            this->sprite.setPosition(this->sprite.getPosition().x, this->sprite.getPosition().y - 4);
            this->sprite.setRotation(0);
            
         }
         else if(sf::Keyboard::isKeyPressed(Down) && this->sprite.getPosition().y+2 < 9*84+46)
         {
            this->sprite.setPosition(this->sprite.getPosition().x, this->sprite.getPosition().y + 4);
            this->sprite.setRotation(180); 
         }             
      }

};

class TankE: public Tank
{
   public:

      TankE(int x, int y):Tank(x,y)
      {this->sprite.setFillColor(sf::Color::Red);}

      void move(std::string direction)
      {
         if(direction=="left" && this->sprite.getPosition().x-2 > 42)
         {
            this->sprite.setPosition(this->sprite.getPosition().x - 4, this->sprite.getPosition().y);
            this->sprite.setRotation(270); 
            
         }
         else if(direction=="right" && this->sprite.getPosition().x+2 < 9*84+42)
         {
            this->sprite.setPosition(this->sprite.getPosition().x + 4, this->sprite.getPosition().y);
            this->sprite.setRotation(90);
            
         }
         else if(direction=="up" && this->sprite.getPosition().y-2 > 46)
         {
            this->sprite.setPosition(this->sprite.getPosition().x, this->sprite.getPosition().y - 4);
            this->sprite.setRotation(0);
            
         }
         else if(direction=="down" && this->sprite.getPosition().y+2 < 9*84+46)
         {
            this->sprite.setPosition(this->sprite.getPosition().x, this->sprite.getPosition().y + 4);
            this->sprite.setRotation(180); 
         }             
      }
};
class Tile
{
protected: 
      sf::RectangleShape sprite;
      std::string type;
      int posX;
      int posY;
      std::vector<sf::Vector2f> adjacents;

public:
      Tile()=default;

      Tile(int x, int y)
      {
      this->posX=x;
      this->posY=y;
      this->sprite=sf::RectangleShape(sf::Vector2f(80,80));
      this->sprite.setPosition(x*84,y*84);
      this->sprite.setFillColor(sf::Color::Green);
      this->type="Tile";

      if(this->posX>0)//left
      this->adjacents.push_back(sf::Vector2f(this->posX-1,this->posY));
      if(this->posY>0)//up
      this->adjacents.push_back(sf::Vector2f(this->posX,this->posY-1));
      if(this->posX<9)//right
      this->adjacents.push_back(sf::Vector2f(this->posX+1,this->posY));
      if(this->posY<9)//down
      this->adjacents.push_back(sf::Vector2f(this->posX,this->posY+1));

      }
      void draw(sf::RenderWindow* window)
      {
         window->draw(this->sprite);
      }

      sf::Vector2f getXY()
      {
         return sf::Vector2f(posX,posY);
      }

      void setXY(sf::Vector2f xy)
      {
         this->posX=xy.x;
         this->posY=xy.y;
         this->sprite.setPosition(posX*84,posY*84);

         this->adjacents.clear();
         if(this->posX>0)//left
         this->adjacents.push_back(sf::Vector2f(this->posX-1,this->posY));
         if(this->posY>0)//up
         this->adjacents.push_back(sf::Vector2f(this->posX,this->posY-1));
         if(this->posX<9)//right
         this->adjacents.push_back(sf::Vector2f(this->posX+1,this->posY));
         if(this->posY<9)//down
         this->adjacents.push_back(sf::Vector2f(this->posX,this->posY+1));
      }

      sf::Color getColor()
      {
         return this->sprite.getFillColor();
      }

      std::string getType()
      {
         return this->type;
      }

      virtual void react()
      {}

      void swapPositions(Tile* Tile2)
      {
         Tile Tile3=*this;
         this->setXY(Tile2->getXY());
         Tile2->setXY(Tile3.getXY());
      }



      std::vector<sf::Vector2f> getAdjacents()
      {
         return this->adjacents;
      }

};

class Base: public Tile
{

   private: bool invincible;
   public:
   Base(int x, int y,sf::Color c): Tile(x,y)
   {
      this->invincible=false;
      this->sprite.setFillColor(c);
      this->type="Base";
   }

   bool getInvincible()
   {
      return this->invincible;
   }
   void toggleInvincible()
   {
      if(this->invincible==true)
      this->invincible=false;
      else
      this->invincible=true;
   }

   void react()
   {
      sf::Color c = this->sprite.getFillColor();
      c.a=128;
      this->sprite.setFillColor(c);
   }
};
class Wall: public Tile
{
   public:
   Wall(int x, int y): Tile(x,y)
   {
      this->sprite.setFillColor(sf::Color(255,255,255,128));
      this->type="Wall";
   }
};
class Bullet
{
   private:
      sf::CircleShape sprite;
      int direction;
      bool onscreen;
      int posX;
      int posY;

   public:
      Bullet()
      {
      this->sprite=sf::CircleShape(20.0f);
      this->sprite.setOrigin(20,20);
      this->sprite.setFillColor(sf::Color::Yellow);
      this->posX=int (this->sprite.getPosition().x + 2)/ 84;
      this->posY=int (this->sprite.getPosition().y + 6)/ 84;
      onscreen=false;
      }

      void resetBullet(Tank tank)
      {
      this->posX=tank.getXY().x;
      this->posY=tank.getXY().y;
      if (tank.getRotation()==0)//up
      {direction=1;this->sprite.setPosition(tank.getPosition().x,tank.getPosition().y-40);}
      else if (tank.getRotation()==90)//right
      {direction=2;this->sprite.setPosition(tank.getPosition().x+40,tank.getPosition().y);}
      else if (tank.getRotation()==180)//down
      {direction=3;this->sprite.setPosition(tank.getPosition().x,tank.getPosition().y+40);}
      else //left
      {direction=4;this->sprite.setPosition(tank.getPosition().x-40,tank.getPosition().y);}
      this->onscreen=true;
      }

      void updatePos()
      {
         this->posX=int (this->sprite.getPosition().x + 2)/ 84;
         this->posY=int (this->sprite.getPosition().y + 6)/ 84;
      }

      void setVisible(bool b)
      {
         this->onscreen=b;
         if(b==false)
         this->sprite.setPosition(420,960);

      }
      
      bool getVisible()
      {return onscreen;}

      sf::Vector2f getXY()
      {
         return sf::Vector2f(this->posX,this->posY);
      }


      void move()
      {
         if (this->direction==1)
         this->sprite.setPosition(this->sprite.getPosition().x,this->sprite.getPosition().y-14);
         if (this->direction==2)
         this->sprite.setPosition(this->sprite.getPosition().x+14,this->sprite.getPosition().y);
         if (this->direction==3)
         this->sprite.setPosition(this->sprite.getPosition().x,this->sprite.getPosition().y+14);
         if (this->direction==4)
         this->sprite.setPosition(this->sprite.getPosition().x-14,this->sprite.getPosition().y);
      }

      void draw(sf::RenderWindow* window)
      {
         window->draw(this->sprite);
      }

      bool checkOutofBounds() 
      {
         if (this->sprite.getPosition().x<=20 || this->sprite.getPosition().y<=20
         || this->sprite.getPosition().x>=802 || this->sprite.getPosition().y>=802)
         return true;

         return false;
      }
      
};

class actualMine
{
   private:
      sf::CircleShape sprite;
      bool onscreen;
      int posX;
      int posY;

   public:

      actualMine()=default;

      actualMine(Tank tank)
      {
      this->sprite=sf::CircleShape(30,6);;
      this->sprite.setFillColor(tank.getColor());
      this->posX=tank.getXY().x;
      this->posY=tank.getXY().y;
      onscreen=false;
      }

      void spawnMine(Tank tank)
      {
      this->posX=tank.getXY().x;
      this->posY=tank.getXY().y;
      this->onscreen=true;
      this->sprite.setPosition(this->posX*84+11,this->posY*84+14);
      }

      void setVisible(bool b)
      {
         this->onscreen=b;
      }
      
      bool getVisible()
      {return onscreen;}

      sf::Vector2f getXY()
      {
         return sf::Vector2f(this->posX,this->posY);
      }

      void draw(sf::RenderWindow* window)
      {
         window->draw(this->sprite);
      }
      
};


class TextObject
{
  protected: sf::Text text;
  protected: sf::Font font;

  public: 
  TextObject()= default;

  TextObject(float x, float y)
  {    
      if(font.loadFromFile("arial.ttf"))
      {
      this->text.setFont(font); 
      this->text.setCharacterSize(24); 
      this->text.setStyle(sf::Text::Bold);
      this->text.setPosition(x,y);
      }
      else std::cout<<"Error!";
  }

  void draw(sf::RenderWindow* window)
      {
         window->draw(this->text);
      }
};

class ScoreObject: public TextObject
{
   private: int score;

   public:
      ScoreObject(float x, float y,sf::Color color):TextObject(x,y)
   {
      this->text.setFillColor(color);
      this->score=0;
      this->text.setString("Score: " + std::to_string(this->score));
   }

     void incrementScore()
     { 
      this->score++; 
      this->text.setString("Score: " + std::to_string(this->score));
     }
     int getScore()
     {
      return this->score;
     }
};

class PowerUpIndicator: public TextObject
{
   private: std::string powerUp;
   
   public:
      PowerUpIndicator(float x, float y,sf::Color color):TextObject(x,y)
   {
      this->text.setFillColor(color);
      this->powerUp="Empty";
      this->text.setString("Empty");
   }
   void setPowerUp(std::string pUp)
   {
      this->powerUp=pUp;
      this->text.setString(this->powerUp);
   }
};
class TimerObject: public TextObject
{
   private: sf::Clock Timer;
   private: int min, sec, milli;

   public:
   TimerObject(float x, float y):TextObject(x,y)
   {
      this->text.setFillColor(sf::Color::White);
      min=0;
      sec=0;
      milli=0;
      
   }
   void startTimer()
   {
      this->Timer.restart();
   }
   void updateTimerObject()
   {
      milli=Timer.getElapsedTime().asMilliseconds()%100;
      sec= int(Timer.getElapsedTime().asSeconds())%60;
      min=Timer.getElapsedTime().asSeconds()/60;
      this->text.setString("Timer: " + std::to_string(min) + ":" + std::to_string(sec) + "." + std::to_string(milli));
   }
   int getMin()
   {
   return this->min;
   }
   int getSec()
   {
   return this->sec;
   }
   
};

void chaosActivate (std::vector <std::vector<Tile*>>* Map, Tank* tank)
{
      srand((unsigned)time(NULL));
      std::vector<Tile*> Bases,notBases;
      std::vector<std::pair<int,int>> basePos,notBasePos;
      int r;
      for(int i=0;i<10;i++)
      for(int j=0;j<10;j++)
      if((*Map)[j][i]->getType()=="Base" && (*Map)[j][i]->getColor() == tank->getColor())
      {
      Bases.push_back((*Map)[j][i]);
      basePos.push_back(std::pair(j,i));
      }
      else if((*Map)[j][i]->getType()=="Tile")
      {
      notBases.push_back((*Map)[j][i]);
      notBasePos.push_back(std::pair(j,i));
      }

      for(int i=0;i<Bases.size();i++)
      {
      r=rand()%notBases.size();
      Bases.at(i)->swapPositions(notBases.at(r));
      std::swap((*Map)[basePos[i].first][basePos[i].second],(*Map)[notBasePos[r].first][notBasePos[r].second]);
      }
      

   
}

std::vector <std::vector<Tile*>> mapCreate (int n,std::pair<int,int> *pSpawn,std::pair<int,int> *eSpawn)
{
   srand((unsigned)time(NULL));
   int i,j,counterP=0,counterE=0,spawnP=rand()%3,spawnE=rand()%3,pModX=rand()%3-1,pModY=rand()%3-1,eModX=rand()%3-1,eModY=rand()%3-1;

   while(pModX==0 && pModY==0)
   {
      pModX=rand()%3-1;
      pModY=rand()%3-1;
   }
   while(eModX==0 && eModY==0)
   {
      eModX=rand()%3-1;
      eModY=rand()%3-1;
   }

   std::vector <std::vector<Tile*>> Map;
   if (n==0)
   {
      for(i=0;i<10;i++){
      Map.push_back(std::vector<Tile*>());
      for(j=0;j<10;j++){
      if(i==1 && j==8 || i==5 && j==7 || i==8 && j==8)
      {
         if(counterE==spawnE)
         *eSpawn=std::pair<int,int>(i+eModX,j+eModY);

         counterE++;
         Map.at(i).push_back(new Base(i,j,sf::Color::Red));
      }
      else if(i==1 && j==1 || i==4 && j==2 || i==8 && j==1)
      {
         if(counterP==spawnP)
         *pSpawn=std::pair<int,int>(i+pModX,j+pModY);

         counterP++;
         Map.at(i).push_back(new Base(i,j,sf::Color::Blue));
      }
      else
      Map.at(i).push_back(new Tile(i,j));}
      } 
   }
   else if(n==1)
   {
      for(i=0;i<10;i++){
      Map.push_back(std::vector<Tile*>());
      for(j=0;j<10;j++){
      if(i==7 && j==1 || i==7 && j==8 || i==7 && j==5)
      {
         if(counterE==spawnE)
         *eSpawn=std::pair<int,int>(i+eModX,j+eModY);

         counterE++;
         Map.at(i).push_back(new Base(i,j,sf::Color::Red));
      }
      else if(i==2 && j==1 || i==2 && j==8 || i==2 && j==5)
      {
         if(counterP==spawnP)
         *pSpawn=std::pair<int,int>(i+pModX,j+pModY);

         counterP++;
         Map.at(i).push_back(new Base(i,j,sf::Color::Blue));
      }
      else if((i==5 && j==5) || (i==4 && j==4) || (i==4 && j==5) || (i==5 && j==4) )
      Map.at(i).push_back(new Wall(i,j));
      else
      Map.at(i).push_back(new Tile(i,j));}
      } 
   }
   else
   {
      for(i=0;i<10;i++){
      Map.push_back(std::vector<Tile*>());
      for(j=0;j<10;j++){
      if(i==1 && j==1 || i==4 && j==1 || i==8 && j==1)
      {
         if(counterE==spawnE)
         *eSpawn=std::pair<int,int>(i+eModX,j+eModY);

         counterE++;
         Map.at(i).push_back(new Base(i,j,sf::Color::Red));
      }
      else if(i==1 && j==8 || i==5 && j==8 || i==8 && j==8)
      {
         if(counterP==spawnP)
         *pSpawn=std::pair<int,int>(i+pModX,j+pModY);

         counterP++;
         Map.at(i).push_back(new Base(i,j,sf::Color::Blue));
      }
      else if(((j==5 || j==4 ) && i!=4 && i!=5 && i!=0 && i!=9) 
      || (j==8 && i==3) || (j==7 && i==3) || (j==1 && i==6) || (j==2 && i==6))
      Map.at(i).push_back(new Wall(i,j));
      else
      Map.at(i).push_back(new Tile(i,j));}
      } 
   }

      //Map[6][5]=new Wall(6,5);// -> Wall created at x=6(+1), and y = 5(+1)
   return Map;
}

bool shouldEnemyShoot(TankE* Enemy,TankP* Player)
{
   if (Enemy->getRotation()==0 && Player->getXY().x == Enemy->getXY().x && Player->getXY().y <= Enemy->getXY().y)
   return true;
   else if (Enemy->getRotation()==180 && Player->getXY().x == Enemy->getXY().x && Player->getXY().y >= Enemy->getXY().y)
   return true;
   else if (Enemy->getRotation()==90 && Player->getXY().x >= Enemy->getXY().x && Player->getXY().y == Enemy->getXY().y)
   return true;
   else if (Enemy->getRotation()==270 && Player->getXY().x <= Enemy->getXY().x && Player->getXY().y == Enemy->getXY().y)
   return true;

   return false;
}

float getDistance(sf::Vector2f PointA, sf::Vector2f PointB)
{
   return abs(PointA.x-PointB.x)+abs(PointA.y-PointB.y);
}


std::vector<std::string> getPathP(
std::vector<std::vector<Tile*>> Map,
TankP* Player,
TankE* Enemy)
{
   std::vector<Tile*> Path;
   std::vector<std::string> Directions;
   if (Player->getXY()==Enemy->getXY())
   {
      Directions.push_back("stop");
      Directions.push_back("end");
      return Directions;
   }

   bool found=false;
   sf::Vector2f Goal=Player->getXY();
   std::unordered_map<Tile*,bool> checkedTiles;
   std::unordered_map<Tile*,Tile*> ParentTiles;//key = child, value = parent

   Tile* End = Map[Goal.x][Goal.y];
   std::queue<Tile*> Queue;
   Queue.push(Map[Enemy->getXY().x][Enemy->getXY().y]);
   std::vector<sf::Vector2f> adjacents;
   ParentTiles[Map[Enemy->getXY().x][Enemy->getXY().y]]=NULL;

   while(!Queue.empty() && !found)
   {  
      if(Queue.front()==End)
         found=true;
      else if (checkedTiles.find(Queue.front())==checkedTiles.end())
      {   
         adjacents = Queue.front()->getAdjacents();
         for(int i=0;i<adjacents.size();i++)
         if(Map[adjacents[i].x][adjacents[i].y]->getType()!="Wall" 
         && checkedTiles.find(Map[adjacents[i].x][adjacents[i].y])==checkedTiles.end())
            {
               ParentTiles[Map[adjacents[i].x][adjacents[i].y]]=Queue.front();
               Queue.push(Map[adjacents[i].x][adjacents[i].y]);
            }
      }
         checkedTiles[Queue.front()]=true;   
         Queue.pop();
   }

   Tile* CurrentTile=End;
   Path.push_back(End);
   while(CurrentTile!=Map[Enemy->getXY().x][Enemy->getXY().y])
   {
      Path.insert(Path.begin(),ParentTiles[CurrentTile]);
      CurrentTile=ParentTiles[CurrentTile];
   }
   for (int i=0;i<Path.size()-1;i++)
   {
      if(Path[i+1]->getXY()-Path[i]->getXY()==sf::Vector2f(-1,0))
      Directions.push_back("left");
      else if(Path[i+1]->getXY()-Path[i]->getXY()==sf::Vector2f(1,0))
      Directions.push_back("right");
      else if(Path[i+1]->getXY()-Path[i]->getXY()==sf::Vector2f(0,1))
      Directions.push_back("down");
      else if(Path[i+1]->getXY()-Path[i]->getXY()==sf::Vector2f(0,-1))
      Directions.push_back("up");
   }
   if(Directions.size()>2)
   {
   Directions.insert(Directions.begin() + 2, "end");
   }
   else 
   Directions.push_back("end");

   return Directions;
}


std::vector<std::string> getPath(
std::vector<std::vector<Tile*>> Map,
std::vector<Tile*> specialTiles,
std::vector<Item*> items,
TankE* Enemy,actualMine* mine)
{
   bool found=false;
   sf::Vector2f Goal=sf::Vector2f(9999999,999999);//placeholder value
   std::vector<Tile*> Path;
   std::vector<std::string> Directions;
   std::unordered_map<Tile*,bool> checkedTiles;
   std::unordered_map<Tile*,Tile*> ParentTiles;//key = child, value = parent

   for(int i=0;i<specialTiles.size();i++)//Find Nearest target
   if(specialTiles[i]->getType()=="Base" && specialTiles[i]->getColor()==sf::Color::Blue)
   if(getDistance(Enemy->getXY(),specialTiles[i]->getXY()) < getDistance(Enemy->getXY(),Goal))
   Goal=specialTiles[i]->getXY();
   for(int i=0;i<items.size();i++)
   if(items[i]->getVisible() == 1 && getDistance(Enemy->getXY(),items[i]->getXY()) < getDistance(Enemy->getXY(),Goal))
   Goal=items[i]->getXY();
   if(Goal==sf::Vector2f(9999999,999999))//prevent errors
   Goal=sf::Vector2f(9,9);
   Tile* End = Map[Goal.x][Goal.y];
   std::queue<Tile*> Queue;
   Queue.push(Map[Enemy->getXY().x][Enemy->getXY().y]);
   std::vector<sf::Vector2f> adjacents;

   ParentTiles[Map[Enemy->getXY().x][Enemy->getXY().y]]=NULL;

   while(!Queue.empty() && !found)//BFS Search
   {  
      if(Queue.front()==End)
         found=true;
      else if (checkedTiles.find(Queue.front())==checkedTiles.end())
      {   
         adjacents = Queue.front()->getAdjacents();
         for(int i=0;i<adjacents.size();i++)
         if(Map[adjacents[i].x][adjacents[i].y]->getType()!="Wall" 
         && (mine->getXY()==Goal||!(adjacents[i]==mine->getXY() && mine->getVisible()))
         && checkedTiles.find(Map[adjacents[i].x][adjacents[i].y])==checkedTiles.end())
            {
               ParentTiles[Map[adjacents[i].x][adjacents[i].y]]=Queue.front();
               Queue.push(Map[adjacents[i].x][adjacents[i].y]);
            }
      }
         checkedTiles[Queue.front()]=true;   
         Queue.pop();
   }

   Tile* CurrentTile=End;
   Path.push_back(End);
   while(CurrentTile!=Map[Enemy->getXY().x][Enemy->getXY().y])//Path Creation
   {
      Path.insert(Path.begin(),ParentTiles[CurrentTile]);
      CurrentTile=ParentTiles[CurrentTile];
   }
   for (int i=0;i<Path.size()-1;i++)//Convert Path to Directions
   {
      if(Path[i+1]->getXY()-Path[i]->getXY()==sf::Vector2f(-1,0))
      Directions.push_back("left");
      else if(Path[i+1]->getXY()-Path[i]->getXY()==sf::Vector2f(1,0))
      Directions.push_back("right");
      else if(Path[i+1]->getXY()-Path[i]->getXY()==sf::Vector2f(0,1))
      Directions.push_back("down");
      else if(Path[i+1]->getXY()-Path[i]->getXY()==sf::Vector2f(0,-1))
      Directions.push_back("up");
   }


   Directions.push_back("end");

   return Directions;
}

void Play(int mapNum)
{
   std::pair<int,int> pSpawn,eSpawn;
   std::vector <std::vector<Tile*>> Map=mapCreate(mapNum,&pSpawn,&eSpawn);
   TankP Player(pSpawn.first,pSpawn.second);
   TankE Enemy(eSpawn.first,eSpawn.second);
   Bullet p,e;
   actualMine pm(Player),em(Enemy);
   bool tenSeconds=false;
   int i,j,c=0,c2=0;
   srand((unsigned)time(NULL));


   sf::RenderWindow window(sf::VideoMode(840, 960), "TRIANGLE TANKS");
   window.setFramerateLimit(30);
   std::vector<Tile*> specialTiles;
   std::vector<sf::Vector2f>specialTileCoords;
   std::vector<Item*> items;
   std::string itemused;
   

      for(i=0;i<10;i++)
      for(j=0;j<10;j++)
      if(Map[j][i]->getType()!="Tile")
      {
      specialTiles.push_back(Map[j][i]);
      specialTileCoords.push_back(Map[j][i]->getXY());
      }

      int r,x,y;
      bool spawnpointfound;
   for(i=0;i<6;i++)
   {
        do{
            spawnpointfound=true;
            x=rand()%10;
            y=rand()%10;
            for(int j=0;j<specialTileCoords.size() && spawnpointfound==true;j++)
            if(specialTileCoords.at(j)==sf::Vector2f(x,y))
            spawnpointfound=false;
         } while(!spawnpointfound);
      r=rand()%3;
      if(r==0)
      items.push_back(new Invincible(x,y));
      else if(r==1)
      items.push_back(new Mine(x,y));
      else if(r==2)
      items.push_back(new Chaos(x,y));
   }
   

   sf::Clock collisionTimer,collisionTimer2,itemTimer,invincibleTimerP,invincibleTimerE;
   TimerObject Timer(0,840);
   ScoreObject pScore(720,840,sf::Color::Blue),eScore(720,880,sf::Color::Red);
   PowerUpIndicator pPowerUp(480,840,sf::Color::Blue),ePowerUp(480,880,sf::Color::Red);
   
   std::vector<std::string> Path;
   Path.push_back("end");
   
   itemTimer.restart();
   Timer.startTimer();
   int counter=106;
   while (window.isOpen()) {
      sf::Event event;

      while (window.pollEvent(event)) {
         if (event.type == sf::Event::Closed)
            window.close();
      }
      window.clear();

      if (tenSeconds==false and invincibleTimerP.getElapsedTime().asSeconds()>=10)
      tenSeconds=true;

      Timer.updateTimerObject();
      Player.updatePos();
      Enemy.updatePos();
      if(p.getVisible())
      p.updatePos();
      if(e.getVisible())
      e.updatePos();

      for (i=0;i<items.size();i++)
      if(itemTimer.getElapsedTime().asSeconds()>=20*(i+1) && items.at(i)->getVisible()==0)
      items.at(i)->setVisible(1);

      for(i=0;i<10;i++)
      for(j=0;j<10;j++)
      Map[j][i]->draw(&window);


      if((counter==0 && getDistance(Player.getXY(),Enemy.getXY())<=3))
      {
         Path=getPathP(Map,&Player,&Enemy);
         counter=0;
      }
      else if(Path[0]=="end")
      {
         Path=getPath(Map,specialTiles,items,&Enemy,&pm);
         counter=0;
      }
      
      if(counter<=21 && collisionTimer2.getElapsedTime().asSeconds()>=0.2)
      {
         Enemy.move(Path[0]);
         counter++;
      }
      else if (counter==22)
      {
         Path.erase(Path.begin());
         counter=0;
      }



      if(shouldEnemyShoot(&Enemy,&Player) && !e.getVisible())
      e.resetBullet(Enemy);

      if(collisionTimer.getElapsedTime().asSeconds()>=0.2)
      {
         Player.move();
         if(sf::Keyboard::isKeyPressed(Shoot) && !p.getVisible())
            p.resetBullet(Player);  
         if(sf::Keyboard::isKeyPressed(Use))
         {
            pPowerUp.setPowerUp("Empty");
            itemused = Player.useItem();
            if(itemused == "Invincible")
            {
               for(i=0;i<specialTiles.size();i++)
               if(specialTiles.at(i)->getType()=="Base" && specialTiles.at(i)->getColor()==Player.getColor())
               ((Base*)(specialTiles.at(i)))->toggleInvincible();
               invincibleTimerP.restart();
            }
            else if(itemused == "Chaos")
            {
               chaosActivate(&Map,&Player);
               Path.insert(Path.begin()+1,"end");
            }
            else if(itemused == "Mine")
            {
               pm.spawnMine(Player);
            }
         }
      }
      //Invincibility Reverter
      for(i=0;i<specialTiles.size();i++)
      if(specialTiles.at(i)->getColor()==Player.getColor()//checks if the tiles are the player's active bases 
      && ((Base*)(specialTiles.at(i)))->getInvincible()//checks if they are currently invincible
      && invincibleTimerP.getElapsedTime().asSeconds()>=10) //checks if 10 seconds have passed since the power-up was used
         ((Base*)(specialTiles.at(i)))->toggleInvincible();//changes them so they can be stepped on again
         else if(specialTiles.at(i)->getColor()==Enemy.getColor()//checks if the tiles are the enemy's active bases 
      && ((Base*)(specialTiles.at(i)))->getInvincible()//checks if they are currently invincible
      && invincibleTimerE.getElapsedTime().asSeconds()>=10) //checks if 10 seconds have passed since the power-up was used
         ((Base*)(specialTiles.at(i)))->toggleInvincible();//changes them so they can be stepped on again

      for(i=0;i<specialTiles.size();i++)
      {
         if(specialTiles.at(i)->getXY()==Player.getXY())
         {
            if (specialTiles[i]->getType()=="Base" && Enemy.getColor()==specialTiles[i]->getColor())
            {
               if (((Base*)specialTiles[i])->getInvincible()==false)
                  specialTiles.at(i)->react();
                else if (((Base*)specialTiles[i])->getInvincible()==true)
               {
                  collisionTimer.restart();
                  Player.unmove(specialTiles[i]->getXY().x,specialTiles[i]->getXY().y);
               }
            }
         
            if (specialTiles[i]->getType()=="Wall")
            {
               collisionTimer.restart();
               Player.unmove(specialTiles[i]->getXY().x,specialTiles[i]->getXY().y);
            }
         }

         if(specialTiles.at(i)->getXY()==Enemy.getXY())
         {
            if (specialTiles[i]->getType()=="Base" && Player.getColor()==specialTiles[i]->getColor())
            {
               if (((Base*)specialTiles[i])->getInvincible()==false)
                  specialTiles.at(i)->react();
                else if (((Base*)specialTiles[i])->getInvincible()==true)
               {
                  collisionTimer2.restart();
                  Enemy.unmove(specialTiles[i]->getXY().x,specialTiles[i]->getXY().y);
                  Path=getPathP(Map,&Player,&Enemy);
               }
            }
         
            if (specialTiles[i]->getType()=="Wall")
            {
               collisionTimer2.restart();
               Enemy.unmove(specialTiles[i]->getXY().x,specialTiles[i]->getXY().y);
            }
         }
      }
      
      for (i=0;i<items.size();i++)
      if((Player.getXY() == items[i]->getXY() || Enemy.getXY() == items[i]->getXY()) && items.at(i)->getVisible()==1)
      {
         items.at(i)->setVisible(2);
         if(Player.getXY() == items[i]->getXY())
         {
            Player.setItem(items[i]->getType());
            pPowerUp.setPowerUp(items[i]->getType());
         }
         else if(Enemy.getXY() == items[i]->getXY())
         {
            if(items[i]->getType() == "Invincible")
            {
               for(i=0;i<specialTiles.size();i++)
               if(specialTiles.at(i)->getType()=="Base" && specialTiles.at(i)->getColor()==Enemy.getColor())
               ((Base*)(specialTiles.at(i)))->toggleInvincible();
               invincibleTimerE.restart();
            }
            else if(items[i]->getType() == "Chaos")
               chaosActivate(&Map,&Enemy);
            else if(items[i]->getType() == "Mine")
               em.spawnMine(Enemy);
            Path.insert(Path.begin()+1,"end");
         }
      }

      

      Player.draw(&window);
      Enemy.draw(&window);

      p.setVisible(!p.checkOutofBounds());
      e.setVisible(!e.checkOutofBounds());
      for(i=0;i<specialTiles.size() && (p.getVisible() || e.getVisible());i++)
      {
         if(specialTiles.at(i)->getXY()==p.getXY() && specialTiles[i]->getType()=="Wall")
         p.setVisible(false);
         
         if(specialTiles.at(i)->getXY()==e.getXY() && specialTiles[i]->getType()=="Wall")
         e.setVisible(false);
      }
      
      if(Enemy.getXY()==p.getXY() && p.getVisible())
      {
         p.setVisible(false);
         Enemy.respawn();
         Path=getPath(Map,specialTiles,items,&Enemy,&pm);
         pScore.incrementScore();
      }
      if (p.getVisible())
      {
      p.move();
      p.draw(&window);
      }

      if(Player.getXY()==e.getXY() && e.getVisible())
      {
         e.setVisible(false);
         Player.respawn();
         Path.insert(Path.begin()+1,"end");
         eScore.incrementScore();
      }
      if (e.getVisible())
      {
      e.move();
      e.draw(&window);
      }

      if(Enemy.getXY()==pm.getXY() && pm.getVisible())
      {
         pm.setVisible(false);
         Enemy.respawn();
         Path=getPath(Map,specialTiles,items,&Enemy,&pm);
      }

      if(Player.getXY()==em.getXY() && em.getVisible())
      {
         em.setVisible(false);
         Player.respawn();
      }

      if(pm.getVisible())
      pm.draw(&window);

      if(em.getVisible())
      em.draw(&window);


      //ui rendering
      Timer.draw(&window);
      pScore.draw(&window);
      eScore.draw(&window);
      pPowerUp.draw(&window);
      ePowerUp.draw(&window);

      for (i=0;i<items.size();i++)
      if(items.at(i)->getVisible()==1)
      items.at(i)->draw(&window);

      c=0;//counter for enemy's destroyed bases
      c2=0;//counter for player's destroyed bases
      for(i=0;i<specialTiles.size() && p.getVisible();i++)
      if(specialTiles[i]->getType()=="Base" && specialTiles[i]->getColor().a == 128 
      && Player.getColor()!=sf::Color(specialTiles[i]->getColor().r,specialTiles[i]->getColor().g,specialTiles[i]->getColor().b,255))
      c++;
      else if(specialTiles[i]->getType()=="Base" && specialTiles[i]->getColor().a == 128 
      && Enemy.getColor()!=sf::Color(specialTiles[i]->getColor().r,specialTiles[i]->getColor().g,specialTiles[i]->getColor().b,255))
      c2++;
      

      if (c==3 ||c2==3||Timer.getMin()==2)
      {
         window.close();
         if(c==3 || c > c2)
         std::cout<<"Player Wins!\n\n";
         else if(c2==3 || c < c2)
         std::cout<<"Computer Wins!\n\n";
         else if (pScore.getScore()>eScore.getScore())
         std::cout<<"Player Wins!\n\n";
         else if (pScore.getScore()<eScore.getScore())
         std::cout<<"Computer Wins!\n\n";
         else
         std::cout<<"It's a draw!\n\n";
      }
      window.display();
   }
}

void assignControls()
{
   system("cls");
   char input;
   std::unordered_map<char,sf::Keyboard::Key> Controls;
   Controls['A']=sf::Keyboard::Key::A;
   Controls['B']=sf::Keyboard::Key::B;
   Controls['C']=sf::Keyboard::Key::C;   
   Controls['D']=sf::Keyboard::Key::D;
   Controls['E']=sf::Keyboard::Key::E;
   Controls['F']=sf::Keyboard::Key::F;
   Controls['G']=sf::Keyboard::Key::G;
   Controls['H']=sf::Keyboard::Key::H;
   Controls['I']=sf::Keyboard::Key::I;   
   Controls['J']=sf::Keyboard::Key::J;
   Controls['K']=sf::Keyboard::Key::K;
   Controls['L']=sf::Keyboard::Key::L;
   Controls['M']=sf::Keyboard::Key::M;
   Controls['N']=sf::Keyboard::Key::N;
   Controls['O']=sf::Keyboard::Key::O;   
   Controls['P']=sf::Keyboard::Key::P;
   Controls['Q']=sf::Keyboard::Key::Q;
   Controls['R']=sf::Keyboard::Key::R;
   Controls['S']=sf::Keyboard::Key::S;
   Controls['T']=sf::Keyboard::Key::T;
   Controls['U']=sf::Keyboard::Key::U;   
   Controls['V']=sf::Keyboard::Key::V;
   Controls['W']=sf::Keyboard::Key::W;
   Controls['X']=sf::Keyboard::Key::X;
   Controls['Y']=sf::Keyboard::Key::Y;   
   Controls['Z']=sf::Keyboard::Key::Z;
   Controls[' ']=sf::Keyboard::Key::Space;
   Controls['1']=sf::Keyboard::Key::Num1;
   Controls['2']=sf::Keyboard::Key::Num2;   
   Controls['3']=sf::Keyboard::Key::Num3;
   Controls['4']=sf::Keyboard::Key::Num4;
   Controls['5']=sf::Keyboard::Key::Num5;
   Controls['6']=sf::Keyboard::Key::Num6;   
   Controls['7']=sf::Keyboard::Key::Num7;
   Controls['8']=sf::Keyboard::Key::Num8;
   Controls['9']=sf::Keyboard::Key::Num9;
   Controls['0']=sf::Keyboard::Key::Num0;
   Controls[13]=sf::Keyboard::Key::Enter;
   Controls['\b']=sf::Keyboard::Key::BackSpace;


   std::cout<<"Use Arrow Keys? (Input (Y/y) if yes): ";
   input=getch();
   if(input=='Y' ||input=='y')
   {
      system("cls");
      Up=sf::Keyboard::Key::Up;
      Down=sf::Keyboard::Key::Down;
      Left=sf::Keyboard::Key::Left;
      Right=sf::Keyboard::Key::Right;

   }
   else{
   system("cls");
   std::cout<<"Input the Key you will be assigning for the following movement.\n\nUp: ";
   input=getch();
   if(Controls.find(input)==Controls.end())
   {
      if(Controls.find(input-32)!=Controls.end())
      input=input-32;
      else input = 'W';
   }
   std::cout<<input<<std::endl<<"Down: ";
   Up=Controls[input];
   input=getch();
   if(Controls.find(input)==Controls.end())
   {
      if(Controls.find(input-32)!=Controls.end())
      input=input-32;
      else input = 'S';
   }
   std::cout<<input<<std::endl<<"Left: ";
   Down=Controls[input];
   input=getch();
   if(Controls.find(input)==Controls.end())
   {
      if(Controls.find(input-32)!=Controls.end())
      input=input-32;
      else input = 'A';
   }
   std::cout<<input<<std::endl<<"Right: ";
   Left=Controls[input];
   input=getch();
   if(Controls.find(input)==Controls.end())
   {
      if(Controls.find(input-32)!=Controls.end())
      input=input-32;
      else input = 'D';
   }
   std::cout<<input<<std::endl;
   Right=Controls[input];
   }
   std::cout<<"Shoot: ";
   input=getch();
   if(Controls.find(input)==Controls.end())
   {
      if(Controls.find(input-32)!=Controls.end())
      input=input-32;
      else input = ' ';
   }
   std::cout<<input<<std::endl<<"Use Item: ";
   Shoot=Controls[input];
   input=getch();
   if(Controls.find(input)==Controls.end())
   {
      if(Controls.find(input-32)!=Controls.end())
      input=input-32;
      else input = 'E';
   }
   std::cout<<input<<std::endl<<"Press any key to go back: ";
   Use=Controls[input];
   getch();
   system("cls");
}

void Menu()
{
   bool close=false;
   char input;
   int battlefield=4;

   while (close==false)
{
   std::cout<<"Main Menu\n\nPlay [1]\nControls [2]\nExit [3]\n\nInput: ";
   std::cin>>input;
   system("cls");
   if (input=='1')
   {
      while(battlefield!=1 && battlefield!=2 && battlefield!=3)
      {
         system("cls");
         std::cout<<"Choose Your Battlefield:\nOpen Field [1]\nCentral Rock [2]\nRuins [3]\n\nInput: ";
         std::cin>>battlefield;
      }
      system("cls");
      Play(battlefield-1);
      battlefield=4; 
   }
   else if (input=='2')
   assignControls();
   else if (input=='3')
   {
      std::cout<<"Are you sure? (Input '1' to quit, anything else to go back.): ";
      std::cin>>input;

      if (input=='1')
      close=true;
      
      system("cls");
   }
}
   
}

int main() {
   
   Menu();
   return 0;
}

