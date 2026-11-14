#include <iostream>
#include <raylib.h>
#include <ctime>
#include <rlgl.h>
#include <cmath>
#include <raymath.h>
#include <vector>

const int WIDTH = 1280;
const int HEIGHT = 720; 
bool showDebug = true;
bool isGameOver = false;
class Game{
public:
    unsigned current_map_offset = 0;
    static const int worldSize = 10000000;
    static const int chunkSize = 16;
    static const int generateDist = 3;
    static const int maxHeight = 20;
    static const int maxTrunk = chunkSize*chunkSize*generateDist;
    static const int maxLeaves = chunkSize*chunkSize*generateDist * 13;
    static const int maxBlock = chunkSize*chunkSize*generateDist*generateDist*maxHeight*4;
    const float maxBlockHeight = 10.0f;
    int i = 0;
    int j = 0;
    int k = 0;
    int wiewDist = 1;
    int chunkCount = 0;
    int chunkX = 0;
    int chunkZ = 0;
    int playerPosX = 0;
    int playerPosY = 0;
    int playerPosZ = 0;
    int facesDirtBlockIndex = 0;
    int facesGrassBlockIndex = 0;
    int cubesIndex = 0;
    int dirtBlockIndex = 0;
    bool renderFront = false;
    bool renderBack = false;
    bool renderTop = false;
    bool renderBottom = false;
    bool renderLeft = false;
    bool renderRight = false;
    enum chunkFacingE {North, East, South, West};
    chunkFacingE playerFacing = North;
    struct faceRender
    {
        bool renderFront = false;
        bool renderBack = false;
        bool renderTop = false;
        bool renderBottom = false;
        bool renderLeft = false;
        bool renderRight = false;
    };
    std::vector<Vector3> cubesPos = std::vector<Vector3>(maxBlock);
    std::vector<Vector3> dirtBlockPos = std::vector<Vector3>(maxBlock);
    std::vector<Vector3> trunkPos = std::vector<Vector3>(maxTrunk);
    std::vector<Vector3> leavesPos = std::vector<Vector3>(maxLeaves);
    std::vector<faceRender> dirkBlockFaces = std::vector<faceRender>(maxBlock);
    std::vector<faceRender> grassBlockfaces = std::vector<faceRender>(maxBlock);
    Texture2D grassBlockTexture = LoadTexture("graphics/grass_block_atlas.png");
    Texture2D oakLogTexture = LoadTexture("graphics/oak_log_atlas.png");
    Texture2D oakLeavesTexture = LoadTexture("graphics/oak_leaves_atlas.png");
    Texture2D dirkBlockTexture = LoadTexture("graphics/dirt_block_atlas.png");
    Texture2D aimCursor = LoadTexture("graphics/aim.png"); 
    Game() {
        srand(time(NULL)); 
        current_map_offset = rand();
        TraceLog(LOG_INFO, "The map offset is: %d", current_map_offset);
        gameOver();
        generate();
    }
    void gameOver(){
            current_map_offset++;
            TraceLog(LOG_INFO, "The map offset is: %d", current_map_offset);
            for (int i = 0;i < maxBlock; i++){ 
                cubesPos[i] = Vector3{0.0f, 0.0f, 0.0f};
                dirtBlockPos[i] = Vector3{0.0f, 0.0f, 0.0f}; 
                dirkBlockFaces[i] = {false, false, false, false, false, false};
                grassBlockfaces[i] = {false, false, false, false, false, false};  
            }
            for (int i = 0; i < maxTrunk; i++){
                trunkPos[i] = Vector3{0.0f, 0.0f, 0.0f};
            }
            for (int i = 0; i < maxLeaves; i++){
                leavesPos[i] = Vector3{0.0f, 0.0f, 0.0f}; 
            }
            chunkX = 0;
            chunkZ = 0;
            chunkCount = 0;
            cubesIndex= 0;
            dirtBlockIndex= 0;
            generate();
            isGameOver = false;
    }
    chunkFacingE getPlayerFacing(Camera3D cameraPlayer) {
        Vector3 forward = Vector3Normalize(Vector3Subtract(cameraPlayer.target, cameraPlayer.position));

        if (std::fabs(forward.x) > std::fabs(forward.z)) {
            if (forward.x > 0.0f) return East;  // +X (Right)
            else return West;                   // -X (Left)
        } else {
            if (forward.z > 0.0f) return South; // +Z (Front)
            else return North;                  // -Z (Back)
        }
    }
    
    void generate(){
        generateChunks(North);
        generateChunks(East);
        generateChunks(South);
        generateChunks(West);
        calcCulling();
    }
    void generateChunks(chunkFacingE chunkFacing){
        switch (chunkFacing){
        case 0:
            TraceLog(LOG_INFO, "generating blocks...");
            for (int x = 0; x < generateDist; x++) {
                for (int z = 0; z < generateDist; z++) {
                    generateBlocks();
                    generateTrees();
                    chunkX += chunkSize;
                }
                chunkX = 0;
                chunkZ += chunkSize;
            }
            chunkCount += chunkSize;
            
            break;
        case 1:
            TraceLog(LOG_INFO, "generating blocks...");
            chunkX = chunkSize * -1;
            chunkZ = 0;
            for (int x = 0; x < generateDist; x++) {
                for (int z = 0; z < generateDist; z++) {
                    generateBlocks();
                    generateTrees();
                    chunkX -= chunkSize;
                }
                chunkX = chunkSize * -1;
                chunkZ += chunkSize;
            }
            chunkCount += chunkSize;
            break;
        case 2:
            TraceLog(LOG_INFO, "generating blocks...");
            chunkX = chunkSize * -1;
            chunkZ = chunkSize * -1;
            for (int x = 0; x < generateDist; x++) {
                for (int z = 0; z < generateDist; z++) {
                    generateBlocks();
                    generateTrees();
                    chunkX -= chunkSize;
                }
                chunkX = chunkSize * -1;
                chunkZ -= chunkSize;
            }
            chunkCount += chunkSize;
            break;
        case 3:
            chunkX = 0;
            chunkZ = chunkSize * -1;    
            TraceLog(LOG_INFO, "generating blocks...");
                for (int x = 0; x < generateDist; x++) {
                    for (int z = 0; z < generateDist; z++) {
                        generateBlocks();
                        generateTrees();
                        chunkX += chunkSize;
                    }
                    chunkX = 0;
                    chunkZ -= chunkSize;
                }
                chunkCount += chunkSize;
                break; 

        default:
            break;
        }
        //TraceLog(LOG_INFO, "generating trees...");
        //generateTrees();
        TraceLog(LOG_INFO, "Done generating");
    }
    void generateBlocks(){
        for (int x = chunkX;x < chunkSize + chunkX; x++){ 
            for (int z = chunkZ;z < chunkSize + chunkZ; z++){
                int secX = x + worldSize;
                int secZ = z + worldSize;
                int height = normValue(secX, secZ);
                for (int y = 0; y < height;y ++){
                    dirtBlockPos[dirtBlockIndex] = Vector3 {x, y, z};
                    dirtBlockIndex++;
                }
                cubesPos[cubesIndex] = Vector3 {x, height, z};
                cubesIndex++;
            } 
        }
    }
    void calcCulling(){
        int totalBlocks = dirtBlockIndex + cubesIndex;
        if (totalBlocks == 0) return;
        int lastPercent = -1;
        TraceLog(LOG_INFO, "Starting face culling (%d blocks)...", totalBlocks);
        
        for (int i = 0;i < dirtBlockIndex; i++){ 
            dirkBlockFaces[i] = checkSideRender(dirtBlockPos[i]);

            int percent = ((i+1)*100)/totalBlocks;
            if (percent != lastPercent){
                TraceLog(LOG_INFO, "Culling progress: %d%% (%d/%d)", percent, i + 1, totalBlocks);
                lastPercent = percent;
            }
        }
        for (int i = 0;i < cubesIndex; i++){ 
            grassBlockfaces[i] = checkSideRender(cubesPos[i]);

            int currentBlock = dirtBlockIndex + i + 1;
            int percent = (currentBlock * 100) / totalBlocks;
            if (percent != lastPercent) {
                TraceLog(LOG_INFO, "Culling progress: %d%% (%d/%d)", percent, currentBlock, totalBlocks);
                lastPercent = percent;
            }
        }
    }
    void generateTrees(){
        for (int x = chunkX;x < chunkSize + chunkX; x++){ 
            for (int z = chunkZ; z < chunkSize + chunkZ; z++){
                if ((rand() % 1000) == 1){
                    int randNum = rand() % 3 + 4;
                    for (int l = 1; l < randNum; l++){
                        trunkPos[j].y = cubesPos[i].y + l;
                        trunkPos[j].x = cubesPos[i].x;
                        trunkPos[j].z = cubesPos[i].z;
                        j++;
                    }
                    leavesPos[k].x = trunkPos[j-1].x;
                    leavesPos[k].y = trunkPos[j-1].y + 1;
                    leavesPos[k].z = trunkPos[j-1].z;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x - 1;
                    leavesPos[k].y = trunkPos[j-1].y + 1;
                    leavesPos[k].z = trunkPos[j-1].z;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x + 1;
                    leavesPos[k].y = trunkPos[j-1].y + 1;
                    leavesPos[k].z = trunkPos[j-1].z;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x;
                    leavesPos[k].y = trunkPos[j-1].y + 1;
                    leavesPos[k].z = trunkPos[j-1].z - 1;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x;
                    leavesPos[k].y = trunkPos[j-1].y + 1;
                    leavesPos[k].z = trunkPos[j-1].z + 1;
                    k++;

                    leavesPos[k].x = trunkPos[j-1].x - 1;
                    leavesPos[k].y = trunkPos[j-1].y;
                    leavesPos[k].z = trunkPos[j-1].z;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x - 1;
                    leavesPos[k].y = trunkPos[j-1].y;
                    leavesPos[k].z = trunkPos[j-1].z - 1;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x + 1;
                    leavesPos[k].y = trunkPos[j-1].y;
                    leavesPos[k].z = trunkPos[j-1].z;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x + 1;
                    leavesPos[k].y = trunkPos[j-1].y;
                    leavesPos[k].z = trunkPos[j-1].z + 1;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x;
                    leavesPos[k].y = trunkPos[j-1].y;
                    leavesPos[k].z = trunkPos[j-1].z - 1;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x - 1;
                    leavesPos[k].y = trunkPos[j-1].y;
                    leavesPos[k].z = trunkPos[j-1].z + 1;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x + 1;
                    leavesPos[k].y = trunkPos[j-1].y;
                    leavesPos[k].z = trunkPos[j-1].z - 1;
                    k++;
                    leavesPos[k].x = trunkPos[j-1].x;
                    leavesPos[k].y = trunkPos[j-1].y;
                    leavesPos[k].z = trunkPos[j-1].z + 1;
                    k++;
                }
                i++;
            }
        }    
        
    }
    bool isVectorInArray(Vector3 pos){
        for (int i = 0; i < dirtBlockIndex; i++){
            if (pos.x == dirtBlockPos[i].x && pos.y == dirtBlockPos[i].y && pos.z == dirtBlockPos[i].z){
                return true;
            }
        }
        for (int i = 0; i < cubesIndex; i++){
            if (pos.x == cubesPos[i].x && pos.y == cubesPos[i].y && pos.z == cubesPos[i].z){
                return true;
            }
        } 
        return false;  
    }
    faceRender checkSideRender(Vector3 vector){
        renderFront = false;
        renderBack = false;
        renderTop = false;
        renderBottom = false;
        renderLeft = false;
        renderRight = false;
        renderTop = !isVectorInArray(Vector3Add(vector, (Vector3){0, 1, 0}));
        renderBottom = !isVectorInArray(Vector3Add(vector, (Vector3){0, -1, 0}));
        renderFront = !isVectorInArray(Vector3Add(vector, (Vector3){0, 0, 1}));
        renderBack = !isVectorInArray(Vector3Add(vector, (Vector3){-0, 0, -1}));
        renderLeft = !isVectorInArray(Vector3Add(vector, (Vector3){-1, 0, 0}));
        renderRight = !isVectorInArray(Vector3Add(vector, (Vector3){1, 0, 0}));
        return {renderFront, renderBack, renderTop, renderBottom, renderLeft, renderRight};
    }
    void drawChunk(){
        drawTerrain();
        drawTrees();
    }
    void drawTerrain(){
        for (int i = 0; i < cubesIndex; i++){
            renderTop = grassBlockfaces[i].renderTop;
            renderBottom = grassBlockfaces[i].renderBottom;
            renderFront = grassBlockfaces[i].renderFront;
            renderBack = grassBlockfaces[i].renderBack;
            renderLeft = grassBlockfaces[i].renderLeft;
            renderRight = grassBlockfaces[i].renderRight;
            DrawCubeTexture(grassBlockTexture, cubesPos[i], 1.0f, 1.0f, 1.0f, WHITE);
            //if (showDebug) DrawCubeWires(cubesPos[i], 1.0f, 1.0f, 1.0f, BLACK); 
        }
        for (int i = 0; i < dirtBlockIndex; i++){
            renderTop = dirkBlockFaces[i].renderTop;
            renderBottom = dirkBlockFaces[i].renderBottom;
            renderFront = dirkBlockFaces[i].renderFront;
            renderBack = dirkBlockFaces[i].renderBack;
            renderLeft = dirkBlockFaces[i].renderLeft;
            renderRight = dirkBlockFaces[i].renderRight;         
            DrawCubeTexture(dirkBlockTexture, dirtBlockPos[i], 1.0f, 1.0f, 1.0f, WHITE);
            //if (showDebug) DrawCubeWires(dirtBlockPos[i], 1.0f, 1.0f, 1.0f, BLACK); 
        }
    }
    void drawTrees(){
        renderFront = true;
        renderBack = true;
        renderTop = true;
        renderBottom = true;
        renderLeft = true;
        renderRight = true;
        for (int i = 0; i < j; i++){ 
            if(trunkPos[i] != Vector3{0,0,0}){
                DrawCubeTexture(oakLogTexture, trunkPos[i], 1.0f, 1.0f, 1.0f, WHITE);
                
                if (showDebug) DrawCubeWires(trunkPos[i], 1.0f, 1.0f, 1.0f, BLACK);   
            }
        }
        for (int i = 0; i < k; i++){
            if(leavesPos[i] != Vector3{0,0,0}){
                DrawCubeTexture(oakLeavesTexture, leavesPos[i], 1.0f, 1.0f, 1.0f, WHITE);
                if (showDebug)  DrawCubeWires(leavesPos[i], 1.0f, 1.0f, 1.0f, BLACK); 

            }
        }
    }
    typedef struct {
        float x, y;
    } vector2;
    
    vector2 randomGradient(int ix, int iy) {
        // No precomputed gradients mean this works for any number of grid coordinates
        const unsigned w = 8 * sizeof(unsigned);
        const unsigned s = w / 2; 
        unsigned a = ix ^ current_map_offset, b = iy ^ current_map_offset;
        a *= 3284157443;
    
        b ^= a << s | a >> w - s;
        b *= 1911520717;
    
        a ^= b << s | b >> w - s;
        a *= 2048419325;
        float random = a * (3.14159265 / ~(~0u >> 1)); // in [0, 2*Pi]
        
        // Create the vector from the angle
        vector2 v;
        v.x = sin(random);
        v.y = cos(random);
    
        return v;
    }
    
    // Computes the dot product of the distance and gradient vectors.
    float dotGridGradient(int ix, int iy, float x, float y) {
        // Get gradient from integer coordinates
        vector2 gradient = randomGradient(ix, iy);
    
        // Compute the distance vector
        float dx = x - (float)ix;
        float dy = y - (float)iy;
    
        // Compute the dot-product
        return (dx * gradient.x + dy * gradient.y);
    }
    
    float interpolate(float a0, float a1, float w)
    {
        return (a1 - a0) * (3.0 - w * 2.0) * w * w + a0;
    }
    
    
    // Sample Perlin noise at coordinates x, y
    float perlin(float x, float y) {
        
        // Determine grid cell corner coordinates
        int x0 = (int)x; 
        int y0 = (int)y;
        int x1 = x0 + 1;
        int y1 = y0 + 1;
    
        // Compute Interpolation weights
        float sx = x - (float)x0;
        float sy = y - (float)y0;
        
        // Compute and interpolate top two corners
        float n0 = dotGridGradient(x0, y0, x, y);
        float n1 = dotGridGradient(x1, y0, x, y);
        float ix0 = interpolate(n0, n1, sx);
    
        // Compute and interpolate bottom two corners
        n0 = dotGridGradient(x0, y1, x, y);
        n1 = dotGridGradient(x1, y1, x, y);
        float ix1 = interpolate(n0, n1, sx);
    
        // Final step: interpolate between the two previously interpolated values, now in y
        float value = interpolate(ix0, ix1, sy);
        
        return value;
    }
    float normValue(int x, int y){
        const int GRID_SIZE = chunkSize;    
        float val = 0;
        float freq = 1;
        float amp = 1;
 
        for (int i = 0; i < 12; i++)
        {
        val += perlin(x * freq / GRID_SIZE, y * freq / GRID_SIZE) * amp;
 
            freq *= 2;
            amp /= 2;
 
        }
 
        // Contrast
        val *= 1.2;
            
        // Clipping
        if (val > 1.0f)
            val = 1.0f;
        else if (val < -1.0f)
            val = -1.0f;
        //normalize for terrain generation for maxBlockHeight
        val = ((val + 1.0f) * 0.5f)* maxBlockHeight;
        return val;
    }
    
    // Draw cube with texture piece applied to all dirkBlockFaces
    void DrawCubeTexture(Texture2D texture, Vector3 position, float width, float height, float length, Color color){
        float x = position.x;
        float y = position.y;
        float z = position.z;
        
        // Normalize coordinates based on the 16x32 texture
        float texWidth = (float)texture.width;
        float texHeight = (float)texture.height;

        // Define the UV boundaries for the two 16x16 squares
        // Square 1 (Sides): Top half of the 16x32 texture
        float sideU_left = 0.0f;
        float sideU_right = 16.0f / texWidth;
        float sideV_top = 0.0f;
        float sideV_bottom = 16.0f / texHeight;

        // Square 2 (Top/Bottom): Bottom half of the 16x32 texture
        float topU_left = 16.0f / texWidth;
        float topU_right = 32.0f / texWidth;
        float topV_top = 0.0f;
        float topV_bottom = 16.0f / texHeight;

        rlSetTexture(texture.id);
        rlBegin(RL_QUADS);
        rlColor4ub(color.r, color.g, color.b, color.a);



        if(renderFront){
            rlNormal3f(0.0f, 0.0f, 1.0f);
            rlTexCoord2f(sideU_left, sideV_bottom);  rlVertex3f(x - width/2, y - height/2, z + length/2);
            rlTexCoord2f(sideU_right, sideV_bottom); rlVertex3f(x + width/2, y - height/2, z + length/2);
            rlTexCoord2f(sideU_right, sideV_top);    rlVertex3f(x + width/2, y + height/2, z + length/2);
            rlTexCoord2f(sideU_left, sideV_top);     rlVertex3f(x - width/2, y + height/2, z + length/2);
        }
        if(renderBack){
                // Back face (Sides texture)
                rlNormal3f(0.0f, 0.0f, - 1.0f);
                rlTexCoord2f(sideU_right, sideV_bottom); rlVertex3f(x - width/2, y - height/2, z - length/2);
                rlTexCoord2f(sideU_right, sideV_top);    rlVertex3f(x - width/2, y + height/2, z - length/2);
                rlTexCoord2f(sideU_left, sideV_top);     rlVertex3f(x + width/2, y + height/2, z - length/2);
                rlTexCoord2f(sideU_left, sideV_bottom);  rlVertex3f(x + width/2, y - height/2, z - length/2);
        }

        if(renderTop){
            // Top face (Top/Bottom texture)
            rlNormal3f(0.0f, 1.0f, 0.0f);
            rlTexCoord2f(topU_left, topV_top);       rlVertex3f(x - width/2, y + height/2, z - length/2);
            rlTexCoord2f(topU_left, topV_bottom);    rlVertex3f(x - width/2, y + height/2, z + length/2);
            rlTexCoord2f(topU_right, topV_bottom);   rlVertex3f(x + width/2, y + height/2, z + length/2);
            rlTexCoord2f(topU_right, topV_top);      rlVertex3f(x + width/2, y + height/2, z - length/2);
        }

        if(renderBottom){
            // Bottom face (Top/Bottom texture)
            rlNormal3f(0.0f, - 1.0f, 0.0f);
            rlTexCoord2f(topU_right, topV_top);      rlVertex3f(x - width/2, y - height/2, z - length/2);
            rlTexCoord2f(topU_left, topV_top);       rlVertex3f(x + width/2, y - height/2, z - length/2);
            rlTexCoord2f(topU_left, topV_bottom);    rlVertex3f(x + width/2, y - height/2, z + length/2);
            rlTexCoord2f(topU_right, topV_bottom);   rlVertex3f(x - width/2, y - height/2, z + length/2);
        }
        if(renderRight){
            // Right face (Sides texture)
            rlNormal3f(1.0f, 0.0f, 0.0f);
            rlTexCoord2f(sideU_right, sideV_bottom); rlVertex3f(x + width/2, y - height/2, z - length/2);
            rlTexCoord2f(sideU_right, sideV_top);    rlVertex3f(x + width/2, y + height/2, z - length/2);
            rlTexCoord2f(sideU_left, sideV_top);     rlVertex3f(x + width/2, y + height/2, z + length/2);
            rlTexCoord2f(sideU_left, sideV_bottom);  rlVertex3f(x + width/2, y - height/2, z + length/2);
        }
        if (renderLeft){
            // Left face (Sides texture)
            rlNormal3f( - 1.0f, 0.0f, 0.0f);
            rlTexCoord2f(sideU_left, sideV_bottom);  rlVertex3f(x - width/2, y - height/2, z - length/2);
            rlTexCoord2f(sideU_right, sideV_bottom); rlVertex3f(x - width/2, y - height/2, z + length/2);
            rlTexCoord2f(sideU_right, sideV_top);    rlVertex3f(x - width/2, y + height/2, z + length/2);
            rlTexCoord2f(sideU_left, sideV_top);     rlVertex3f(x - width/2, y + height/2, z - length/2);
        }

        rlEnd();
        rlSetTexture(0);
    }
};

int main(){
    std::cout << "Starting game..." << std::endl;
    InitWindow(WIDTH, HEIGHT, "Shitcraft");
    Game game = Game();
    DisableCursor();
    ToggleFullscreen();
    SetTargetFPS(0);  
    Camera3D camera = {0};
    camera.position = (Vector3){ 1, game.cubesPos[0].y+1, 1 };
    camera.target = (Vector3){ 0.0f, 1.0f, 0.0f};
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 70.0f;  
    camera.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_F11)) {ToggleFullscreen();} 
        else if (IsKeyPressed(KEY_F3)) {showDebug = !showDebug;}
        UpdateCamera(&camera, CAMERA_FREE);
        if (IsKeyPressed(KEY_R)) isGameOver = true;
        if (IsKeyPressed(KEY_F)) SetTargetFPS(75);

        BeginDrawing();
        ClearBackground(WHITE);

        BeginMode3D(camera);
        
        
        game.playerPosX = camera.position.x;
        game.playerPosY = camera.position.y;
        game.playerPosZ = camera.position.z;
        game.playerFacing = game.getPlayerFacing(camera);
        game.drawChunk();
        
        if (showDebug) {DrawGrid(game.chunkSize*2, 1.0f);}
        
        EndMode3D();

        DrawTexture(game.aimCursor, GetScreenWidth()/2 ,GetScreenHeight()/2, WHITE);
        
        if (isGameOver){game.gameOver();}

        if (showDebug){
            DrawFPS(10,10); 
            DrawText(TextFormat("g++ version: %d", __cplusplus), GetScreenWidth() - 210, 10, 20, DARKGREEN); 
            DrawText(TextFormat("position: x: %d y: %d z: %d", game.playerPosX, game.playerPosY, game.playerPosZ), 10, 30, 20, DARKGREEN);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
    
}