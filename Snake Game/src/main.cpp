//Import necessary libraries
#include<iostream>
#include<windows.h>
#include<chrono>
#include<vector>
#include<random>

//Define the random number generator function
std::random_device rd;
std::mt19937 gen(rd());

//Define the player object and position structures
struct position{
    int x=0;
    int y=0;
};
struct snake{
    int x=0;
    int y=0;
    int size=0;
    int direction=0;
    int width=10;
    int height=10;
    std::vector<position>path;
};
struct fruit{
    int x=0;
    int y=0;
    int width=10;
    int height=10;
};
fruit apple;
snake player;

//Define the window procedure function to handle messages sent to the window
LRESULT CALLBACK WndProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
){
    //Define a switch statement to handle different messages sent to the window
    switch(msg){

        //Find the window center to define the starting position of the player object
        case WM_SIZE:{
            RECT rect;
            GetClientRect(hwnd,&rect);
            player.x=((rect.left+rect.right)/2)-10;
            player.y=((rect.top+rect.bottom)/2)-10;std::uniform_int_distribution<> xDistribution(0, rect.right/10);
            apple.x=std::uniform_int_distribution<>(0,(rect.right-10)/10)(gen)*10;
            apple.y=std::uniform_int_distribution<>(0,(rect.bottom-10)/10)(gen)*10;
            return 0;
        }
        //Handle the WM_KEYDOWN message to detect when a key is pressed
        case WM_KEYDOWN:{
            if(wParam==VK_ESCAPE){
                DestroyWindow(hwnd);
            }
            if(wParam==VK_UP||wParam=='W'){
                player.direction=0;
            }
            if(wParam==VK_DOWN||wParam=='S'){
                player.direction=1;
            }
            if(wParam==VK_LEFT||wParam=='A'){
                player.direction=2;
            }
            if(wParam==VK_RIGHT||wParam=='D'){
                player.direction=3;
            }
            return 0;
        }
        //Create a case for the WM_PAINT message to handle window painting
        case WM_PAINT:{
            PAINTSTRUCT ps;
            HDC hdc=BeginPaint(hwnd,&ps);

            //Define the necessary tools
            HPEN outlinePen=CreatePen(PS_SOLID,2,RGB(0,0,0));
            HBRUSH snakeBrush=CreateSolidBrush(RGB(0,128,0));
            HBRUSH appleBrush=CreateSolidBrush(RGB(255,0,0));

            //Select the tools into the device context
            SelectObject(hdc,snakeBrush);
            SelectObject(hdc,outlinePen);

            //Build the objects using the defined tools
            Rectangle(hdc,player.x,player.y,player.x+player.width,player.y+player.height);
            for(int i=0;i<player.size;i++){
                Rectangle(hdc,player.path[i].x,player.path[i].y,player.path[i].x+player.width,player.path[i].y+player.height);
            }
            //Select the apple brush and draw the apple object
            SelectObject(hdc,appleBrush);
            Rectangle(hdc,apple.x,apple.y,apple.x+apple.width,apple.y+apple.height);

            //Close the painting process
            DeleteObject(appleBrush);
            DeleteObject(snakeBrush);
            DeleteObject(outlinePen);
            EndPaint(hwnd,&ps);
            return 0;
        }
        //Handle the WM_DESTROY message to close the window
        case WM_DESTROY:{
            PostQuitMessage(0);
            return 0;
        }
    }
    //Call the default window procedure for any unhandled messages
    return DefWindowProc(hwnd,msg,wParam,lParam);
}

//Define a function to reset the game state
void resetGame(HWND hwnd){
    player.size=0;
    player.direction=0;
    player.path.clear();
    player.path.resize(player.size+1);
    RECT rect;
    GetClientRect(GetActiveWindow(),&rect);
    player.x=((rect.left+rect.right)/2)-10;
    player.y=((rect.top+rect.bottom)/2)-10;
    apple.x=std::uniform_int_distribution<>(0,(rect.right-10)/10)(gen)*10;
    apple.y=std::uniform_int_distribution<>(0,(rect.bottom-10)/10)(gen)*10;
}

//Define the window builder function
HWND windowBuilder(){

    //Define the window class structure
    WNDCLASSEXW wc{};

    //Define the window class properties
    wc.cbSize=sizeof(WNDCLASSEXW);
    wc.style=CS_HREDRAW|CS_VREDRAW;
    wc.lpfnWndProc=WndProc;
    wc.hInstance=GetModuleHandleW(NULL);
    wc.lpszClassName=L"GameWindowClass";
    wc.hCursor=LoadCursorW(NULL,MAKEINTRESOURCEW(32512));
    wc.hbrBackground=(HBRUSH)(COLOR_GRAYTEXT+1);

    //Register the window class and check if the window class was registered successfully
    ATOM classAtom=RegisterClassExW(&wc);
    if(classAtom==0){
        std::cout<<"Error00: Window class registration failed!"<<std::endl;
        return NULL;
    }
    //Build the window using CreateWindowExW function
    HWND hwnd=CreateWindowExW(
        0,
        L"GameWindowClass",
        L"Snake Game",
        WS_VISIBLE|WS_POPUP|WS_MAXIMIZE,
        100,
        100,
        800,
        600,
        NULL,
        NULL,
        wc.hInstance,
        NULL
    );
    //Check if the window was created successfully
    if(hwnd==NULL){
        std::cout<<"Error01: Window creation failed!"<<std::endl;
        return NULL;
    }
    //Return the handle to the window
    return hwnd;
}
//Set up the message loop to keep the window open
bool messageHandler(){
    MSG msg;
    BOOL result;
    while((result=PeekMessage(&msg,NULL,0,0,PM_REMOVE))!=0){
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    if(result==-1){
        std::cout<<"Error02: Message loop failed!"<<std::endl;
    }
    if(msg.message==WM_QUIT){
        return false;
    }
    return true;
}
//Main function
int main(){
    
    //Import the HWND handle
    HWND hwnd=windowBuilder();

    //Set the initial size of the player path vector
    player.path.resize(player.size+1);

    //Execute the window builder fundction
    windowBuilder();

    //Update the game state and repaint the screen each tick and execute the message handler function
    auto startTime=std::chrono::steady_clock::now();
    while(messageHandler()){        

        //Set up the game clock and define the length of each tick
        auto currentTime=std::chrono::steady_clock::now();
        auto elapsedTime=currentTime-startTime;
        if(elapsedTime>=std::chrono::milliseconds(100)){

            //Save the current player position to the path vector
            for(int i=static_cast<int>(player.path.size())-1;i>0;i--){
                player.path[i]=player.path[i-1];
            }
            player.path[0].x=player.x;
            player.path[0].y=player.y;

            //Update the player position based on the current direction
            switch(player.direction){
                case 0:
                    player.y-=player.height;
                    break;
                case 1:
                    player.y+=player.height;
                    break;
                case 2:
                    player.x-=player.width;
                    break;
                case 3:
                    player.x+=player.width;
                    break;
            }
            //Check for the important collision events
            RECT rect;
            GetClientRect(hwnd,&rect);
            if(player.x<rect.left||
               player.y<rect.top||
               player.x+player.width>rect.right||
               player.y+player.height>rect.bottom){
                resetGame(hwnd);
            }
            for(int i=0;i<player.size-1;i++){  
                if(player.x==player.path[i].x&&player.y==player.path[i].y){
                    resetGame(hwnd);
                    break;
                }
            }
            if(player.x==apple.x&&player.y==apple.y){
                player.size++;
                player.path.resize(player.size+1);
                apple.x=std::uniform_int_distribution<>(0,(rect.right-10)/10)(gen)*10;
                apple.y=std::uniform_int_distribution<>(0,(rect.bottom-10)/10)(gen)*10;
            }
            //Repaint the window to reflect the updated game state
            InvalidateRect(hwnd, NULL, TRUE);

            //Reset the start time for the next tick
            startTime=currentTime;
        }
    }
    return 0;
}
