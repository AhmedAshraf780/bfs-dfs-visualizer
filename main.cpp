#include <array>
#include <cstdio>
#include <cstring>
#include <queue>
#include<raylib.h>
#include <stack>
enum class Algo {
        BFS,
        DFS
};


class bfs{
public:
        // constructor
        bfs(Algo algo){
                for(int y = 0; y < MAX_NODES_ROW; y++){
                        for(int x = 0; x < MAX_NODES_ROW; x++){
                                Node node {x,y,false};
                                b_grid[y][x] = node;
                        }
                }
                b_start_node = get_node(0,0);
                b_end_node = get_random_node();
                b_queue.push(b_start_node);
                b_stack.push(b_start_node);
                this->algo = algo;
        }
        void update(){
                if(!b_is_running){
                        return;
                }
                timer += GetFrameTime();
                if (timer >= delay) {
                        if(algo == Algo::BFS){
                                run_bfs();
                        }else if(algo == Algo::DFS){
                                run_dfs();
                        }
                        timer = 0;
                }
        }
        void draw(){
                if(b_found){
                        DrawText("Target Found!", 10, 10, 20, GREEN);
                }
                for(int i = 0; i < MAX_NODES_ROW; i++){
                        for(int j = 0; j < MAX_NODES_ROW; j++){
                                Node *node = get_node(j,i);
                                int x = j * (NODE_SIZE + padding) + 50;
                                int y = i * (NODE_SIZE + padding) + 50;

                                if(node->visited){
                                        DrawRectangle(x, y, NODE_SIZE, NODE_SIZE, BLUE);
                                        DrawRectangleLines(x, y, NODE_SIZE, NODE_SIZE, BLACK);
                                        continue;
                                }

                                if(node == b_start_node){
                                        DrawRectangle(x, y, NODE_SIZE, NODE_SIZE, GREEN);
                                        DrawRectangleLines(x, y, NODE_SIZE, NODE_SIZE, BLACK);
                                        continue;
                                }

                                if(node == b_end_node){
                                        DrawRectangle(x, y, NODE_SIZE, NODE_SIZE, RED);
                                        DrawRectangleLines(x, y, NODE_SIZE, NODE_SIZE, BLACK);
                                        continue;
                                }
                                DrawRectangle(x, y, NODE_SIZE, NODE_SIZE, DARKGRAY);
                                DrawRectangleLines(x, y, NODE_SIZE, NODE_SIZE, BLACK);
                        }
                }
        }

private:
        static constexpr int MAX_NODES_ROW {10};
        static constexpr int NODE_SIZE {80};
        static constexpr int  padding {10};
        float timer {0};
        float delay {0.1f};
        struct Node{
                int x {};
                int y {};
                bool visited {};
                bool in_container {};
        };

        std::array<std::array<Node, MAX_NODES_ROW >,MAX_NODES_ROW > b_grid {};
        std::vector<std::pair<int,int>> directions {{0,1},{0,-1},{1,0},{-1,0}};
        std::queue<Node*>b_queue {};
        std::stack<Node*>b_stack {};
        bool b_is_running {true};
        bool b_found {false};
        Node* b_start_node {};
        Node* b_end_node {};

        Algo algo {Algo::BFS};

private:
        Node* get_node(int x, int y){
                if(x < 0 || x >= MAX_NODES_ROW || y < 0 || y >= MAX_NODES_ROW)
                        return nullptr;
                return &b_grid[y][x];
        }

        Node* get_random_node() {
                int x = GetRandomValue(0, MAX_NODES_ROW - 1);
                int y = GetRandomValue(0, MAX_NODES_ROW - 1);
                return get_node(x, y);
        }

        void run_bfs(){
                if(b_queue.empty()){
                        b_is_running = false;
                        return;
                }

                Node* current = b_queue.front();
                b_queue.pop();
                current->visited = true;

                if(current == b_end_node){
                        b_is_running = false;
                        b_found = true;
                        return;
                }

                for(auto[dir_x, dir_y] : directions){
                        Node* next = get_node(current->x + dir_x, current->y + dir_y);

                        if(!next || next->visited || next->in_container)continue;

                        next->in_container = true;
                        b_queue.push(next);
                }
        }
        void run_dfs(){
                if(b_stack.empty()){
                        b_is_running = false;
                        return;
                }

                Node* current = b_stack.top();
                b_stack.pop();
                current->visited = true;

                if(current == b_end_node){
                        b_is_running = false;
                        b_found = true;
                        return;
                }

                for(auto[dir_x, dir_y] : directions){
                        Node* next = get_node(current->x + dir_x, current->y + dir_y);

                        if(!next || next->visited || next->in_container)continue;

                        next->in_container = true;
                        b_stack.push(next);
                }
        }
};

int main(int argc, char** argv){
        printf("how ya diong%s\n",argv[0]);
        if(argc < 2){
                printf("Usage: %s [BFS|DFS]\n", argv[0]);
                return 0;
        }
        Algo algo {Algo::BFS};
        if(strcmp(argv[1], "b") == 0){
                algo = Algo::BFS;
        }else if(strcmp(argv[1], "d") == 0){
                algo = Algo::DFS;
        }
        
        InitWindow(1000, 1000, "BFS Visualizer");
        SetTargetFPS(60);

        bfs bf {algo};
        while(!WindowShouldClose()){
                bf.update();
                BeginDrawing();
                ClearBackground(BLACK);
                bf.draw();
                EndDrawing();
        }
        return 0;
}
