#include <iostream>
#include <cmath>
#include <cstdlib>
using namespace std;

const int row =20;
const int column =40 ;
const float G = 0.5f;
int stars[4] = {0, 0, 0, 0};
int level = 1;
int score=0;
int enemyhit = 0;
char gamemap[row][column];


struct StarBullet {
    float x, y;
    float vx, vy;
    bool active;
};


void setupgamemap(int level);
void drawgamemap(float px, float py);
bool checkCollision(StarBullet &bullet, int &enemyHit);
bool tick(StarBullet &bullet, int &enemyHit);
void playlevel(int level);
void howToPlay();
void showProgress();
void menu();




void setupgamemap(int level) {
    for (int i = 0; i < row; ++i) {
    for (int j = 0; j < column; ++j) {
        gamemap[i][j] = ' ';
        }
    }
        gamemap[row - 2][10] ='P';

    for (int j = 0; j < column; j++) {
        gamemap[0][j] = '-';
        gamemap[row-1][j] = '-';
    }
    for (int i = 0; i < row; i++) {
        gamemap[i][0] = '|';
        gamemap[i][column-1] = '|';
}

     if (level == 1) {
        gamemap[15][30] = 'E';

    }
     else if (level == 2&& stars[1]==1) {
        gamemap[6][30] = 'E';
         for(int i = 12; i < 17; i++) {
        gamemap[i][20] = '#';
         }
    }
     else if (level == 3) {
        gamemap[12][35] = 'E';
        gamemap[13][35] = 'E';
        gamemap[14][35] = '#';
        gamemap[11][35] = '#';

    }
      else if(level==4){
        gamemap[10][25]='E';
              for(int i=0;i<row ;++i){
                if(i%2==0)
                gamemap[i][20]='#';
                else
                gamemap[i][20]=' ';

                }
    }
}

void drawgamemap(float px, float py) {
    system("cls");
    for (int i = 0; i < row; i++) {
    for (int j = 0; j < column; j++) {
            if ((int)py == i && (int)px == j && px >= 0 && py >= 0) {
                cout << '*';
                }
            else {
                cout << gamemap[i][j];}
        }
                cout << endl;
    }
}

bool checkCollision(StarBullet &bullet, int &enemyHit) {
    int x = (int)bullet.x;
    int y = (int)bullet.y;


    if (x < 0 || x >= column || y < 0 || y >= row) {
        bullet.active = false;
        return false;
    }


    if (gamemap[y][x] == '#') {
        bullet.active = false;
        return false;
    }


    if (gamemap[y][x] == 'E') {
        gamemap[y][x] = ' ';
        enemyhit = 1;
        bullet.active = false;
        return true;
    }

    return false;
}

bool tick(StarBullet &bullet, int &hitEnemy) {
    if (!bullet.active) {
        return false;
    }

    bullet.x += bullet.vx;
    bullet.y += bullet.vy;
    bullet.vy += G;


    return checkCollision(bullet, enemyhit);
}

void playlevel(int level)
 {
    setupgamemap(level);
    enemyhit=0;
    float angle, speed;
    cout << "Angle (0-90 degrees): ";
    cin >> angle;

    cout << "Speed (1-20): ";
    cin >> speed;


    float rad = angle * 3.14159f / 180.0f;

    StarBullet bullet;
    bullet.x = 11;
    bullet.y = row - 2;
    bullet.vx = speed * cos(rad);
    bullet.vy = -speed * sin(rad);
    bullet.active = true;

    cin.ignore();

while (bullet.active) {
        drawgamemap(bullet.x, bullet.y);

        cout<<"\nPress Enter for next tick or Q to quit level\n";
        char input=cin.get();
        if (input=='q'||input=='Q'){
            bullet.active=false;
            cout<<"Exist level.\n";
            break;
        }
        tick(bullet,enemyhit);
}

    if (enemyhit==1) {
        if (stars[level - 1] < 4)
            stars[level - 1] += 1;
            score+=100;

        cout<< "score for this level:100\n";
        cout << "you passed!\n";
    }
     else {
        cout << "You missed!\n";
    }

    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

void howToPlay() {
    system("cls");
    cout << "HOW TO PLAY\n";
    cout << "-----------\n";
    cout << "- Enter angle and speed to shoot\n";
    cout << "- '*' is projectile\n";
    cout << "- 'E' is enemy\n";
    cout << "- '#' is wall\n";
    cout << "- You need to shoot the star bullet to the enemy\n";
    cout << "- If it hits an enemy, you get points.\n";
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

void showProgress() {
    system("cls");
    cout << "PROGRESS:\n";
    cout << "---------\n";
    for (int i = 0; i < 4; i++) {
        cout << "Level " << i + 1 << " : "<<"stars:"<< stars[i] << "/4 stars\n";
       }
       cout <<"scores:"<< score <<endl;

    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

void menu() {
    int choice;
    while (true) {
        system("cls");
        cout << "CONSOLE LAUNCHER GAME\n";
        cout << "---------------------\n";
        cout << "1. Start (Choose Level)\n";
        cout << "2. Progress\n";
        cout << "3. How to Play\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            int level;
            cout << "Choose Level (1-4): ";
            cin >> level;

            if (level >= 1 && level <= 4) {
                playlevel(level);
            }
             else {
                cout << "Invalid level!\n";
                cin.ignore();
                cin.get();
            }
        }
        else if (choice == 3) {
            howToPlay();
        }
        else if (choice == 2) {
            showProgress();
        }
        else if (choice == 0) {
            break;
        }
    }
}

int main() {
    menu();
    return 0;
}
