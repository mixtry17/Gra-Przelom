#include "raylib.h"
#include "raymath.h"
#include "resource_dir.h"

#define RLIGHTS_IMPLEMENTATION
#include "rlights.h"      //shadery

Camera camera = { 0 };
bool tura = 0; // 0 - tura bialych, 1 - tura czarnych

struct Pawn {
	int pos_z = 1;
	int pos_x = 1;
	bool color = 0;  //0 - bialy, 1 - czarny
	BoundingBox hitbox = BoundingBox{0};
	bool selected = false;
	bool taken = false;
};

void DrawPawn(Model model, Pawn& pawn) {     //rysowanie pionkow na ekranie, (model pionka, pionek)
	if (!pawn.taken) {
		Vector3 vec;
		vec.y = 3.1;
		vec.x = -9.0 + pawn.pos_x * 2;
		vec.z = 9.0 - pawn.pos_z * 2;

		if (pawn.color == 0)
			DrawModel(model, vec, 1.0, RAYWHITE);
		else
			DrawModel(model, vec, 1.0, BLACK);
		pawn.hitbox = GetModelBoundingBox(model);
		pawn.hitbox.min = Vector3Add(pawn.hitbox.min, vec);
		pawn.hitbox.max = Vector3Add(pawn.hitbox.max, vec);
	}
}

void WhiteMoves(int sel, Pawn pawn[], Pawn enemy[]) {              //ruch bialych (wybrany bialy pionek, tablica z bialymi pionkami, tablica z czarnymi pionkami)

	bool skip1=0;
	bool skip2 = 0;
	bool skip3 = 0;

	for (int i = 0; i < 16; i++) {
		if (pawn[i].pos_x == pawn[sel].pos_x && pawn[i].pos_z == pawn[sel].pos_z + 1)
			skip1 = 1;
		if (pawn[i].pos_x == pawn[sel].pos_x + 1 && pawn[i].pos_z == pawn[sel].pos_z + 1)
			skip2 = 1;
		if (pawn[i].pos_x == pawn[sel].pos_x - 1 && pawn[i].pos_z == pawn[sel].pos_z + 1)
			skip3 = 1;
	}


	if (!skip1 && (pawn[sel].pos_z + 1) >= 1 && (pawn[sel].pos_z + 1) <= 8) {
		DrawPlane(Vector3{ -9.0f + pawn[sel].pos_x * 2 ,1.61f, 9.0f - (pawn[sel].pos_z + 1) * 2 }, Vector2{ 2.0f,2.0f }, GREEN);
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			if (GetRayCollisionQuad(GetScreenToWorldRay(GetMousePosition(), camera),
				Vector3{ (-9.0f + pawn[sel].pos_x * 2) - 1, 1.6f, 9.0f - (pawn[sel].pos_z + 1) * 2 },
				Vector3{ (-9.0f + pawn[sel].pos_x * 2) + 1, 1.6f, 9.0f - (pawn[sel].pos_z + 1) * 2 },
				Vector3{ (-9.0f + pawn[sel].pos_x * 2), 1.6f, (9.0f - (pawn[sel].pos_z + 1) * 2) - 1 },
				Vector3{ (-9.0f + pawn[sel].pos_x * 2), 1.6f, (9.0f - (pawn[sel].pos_z + 1) * 2) + 1 } ).hit) {
				pawn[sel].pos_z++;
				tura = !tura;
			}
		}
	}

	if (!skip2 && (pawn[sel].pos_z + 1) >= 1 && (pawn[sel].pos_z + 1) <= 8 && (pawn[sel].pos_x + 1) >= 1 && (pawn[sel].pos_x + 1) <= 8) {
		DrawPlane(Vector3{ -9.0f + (pawn[sel].pos_x + 1) * 2 ,1.61f, 9.0f - (pawn[sel].pos_z + 1) * 2 }, Vector2{ 2,2 }, GREEN);
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			if (GetRayCollisionQuad(GetScreenToWorldRay(GetMousePosition(), camera),
				Vector3{ (-9.0f + (pawn[sel].pos_x + 1) * 2) - 1, 1.6f, 9.0f - (pawn[sel].pos_z + 1) * 2 },
				Vector3{ (-9.0f + (pawn[sel].pos_x + 1) * 2) + 1, 1.6f, 9.0f - (pawn[sel].pos_z + 1) * 2 },
				Vector3{ (-9.0f + (pawn[sel].pos_x + 1) * 2), 1.6f, (9.0f - (pawn[sel].pos_z + 1) * 2) - 1 },
				Vector3{ (-9.0f + (pawn[sel].pos_x + 1) * 2), 1.6f, (9.0f - (pawn[sel].pos_z + 1) * 2) + 1 }).hit) {
				pawn[sel].pos_z++;
				pawn[sel].pos_x++;
				tura = !tura;
			}
		}
	}

	if (!skip3 && (pawn[sel].pos_z + 1) >= 1 && (pawn[sel].pos_z + 1) <= 8 && (pawn[sel].pos_x - 1) >= 1 && (pawn[sel].pos_x - 1) <= 8) {
		DrawPlane(Vector3{ -9.0f + (pawn[sel].pos_x - 1) * 2 ,1.61f, 9.0f - (pawn[sel].pos_z + 1) * 2 }, Vector2{ 2,2 }, GREEN);
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			if (GetRayCollisionQuad(GetScreenToWorldRay(GetMousePosition(), camera),
				Vector3{ (-9.0f + (pawn[sel].pos_x - 1) * 2) - 1, 1.6f, 9.0f - (pawn[sel].pos_z + 1) * 2 },
				Vector3{ (-9.0f + (pawn[sel].pos_x - 1) * 2) + 1, 1.6f, 9.0f - (pawn[sel].pos_z + 1) * 2 },
				Vector3{ (-9.0f + (pawn[sel].pos_x - 1) * 2), 1.6f, (9.0f - (pawn[sel].pos_z + 1) * 2) - 1 },
				Vector3{ (-9.0f + (pawn[sel].pos_x - 1) * 2), 1.6f, (9.0f - (pawn[sel].pos_z + 1) * 2) + 1 }).hit) {
				pawn[sel].pos_z++;
				pawn[sel].pos_x--;
				tura = !tura;
			}
		}
	}

	for (int i = 0; i < 16; i++) {
		if (pawn[sel].pos_x == enemy[i].pos_x && pawn[sel].pos_z == enemy[i].pos_z) {
			enemy[i].pos_x = -1;
			enemy[i].pos_z = -1;
			enemy[i].hitbox = BoundingBox{ 0 };
			enemy[i].taken = 1;
		}
	}

}

void BlackMoves(int sel, Pawn pawn[], Pawn enemy[]) {               //ruch czarnych (wybrany czarny pionek, tablica z czarnymi pionkami, tablica z bialymi pionkami)

	bool skip1 = 0;
	bool skip2 = 0;
	bool skip3 = 0;

	for (int i = 0; i < 16; i++) {
		if (pawn[i].pos_x == pawn[sel].pos_x && pawn[i].pos_z == pawn[sel].pos_z - 1)
			skip1 = 1;
		if (pawn[i].pos_x == pawn[sel].pos_x + 1 && pawn[i].pos_z == pawn[sel].pos_z - 1)
			skip2 = 1;
		if (pawn[i].pos_x == pawn[sel].pos_x - 1 && pawn[i].pos_z == pawn[sel].pos_z - 1)
			skip3 = 1;
	}


	if (!skip1 && (pawn[sel].pos_z + 1) >= 1 && (pawn[sel].pos_z - 1) <= 8) {
		DrawPlane(Vector3{ -9.0f + pawn[sel].pos_x * 2 ,1.61f, 9.0f - (pawn[sel].pos_z - 1) * 2 }, Vector2{ 2.0f,2.0f }, GREEN);
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			if (GetRayCollisionQuad(GetScreenToWorldRay(GetMousePosition(), camera),
				Vector3{ (-9.0f + pawn[sel].pos_x * 2) - 1, 1.6f, 9.0f - (pawn[sel].pos_z - 1) * 2 },
				Vector3{ (-9.0f + pawn[sel].pos_x * 2) + 1, 1.6f, 9.0f - (pawn[sel].pos_z - 1) * 2 },
				Vector3{ (-9.0f + pawn[sel].pos_x * 2), 1.6f, (9.0f - (pawn[sel].pos_z - 1) * 2) - 1 },
				Vector3{ (-9.0f + pawn[sel].pos_x * 2), 1.6f, (9.0f - (pawn[sel].pos_z - 1) * 2) + 1 }).hit){
				pawn[sel].pos_z--;
				tura = !tura;
			}
		}
	}

	if (!skip2 && (pawn[sel].pos_z - 1) >= 1 && (pawn[sel].pos_z - 1) <= 8 && (pawn[sel].pos_x + 1) >= 1 && (pawn[sel].pos_x + 1) <= 8) {
		DrawPlane(Vector3{ -9.0f + (pawn[sel].pos_x + 1) * 2 ,1.61f, 9.0f - (pawn[sel].pos_z - 1) * 2 }, Vector2{ 2,2 }, GREEN);
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			if (GetRayCollisionQuad(GetScreenToWorldRay(GetMousePosition(), camera),
				Vector3{ (-9.0f + (pawn[sel].pos_x + 1) * 2) - 1, 1.6f, 9.0f - (pawn[sel].pos_z - 1) * 2 },
				Vector3{ (-9.0f + (pawn[sel].pos_x + 1) * 2) + 1, 1.6f, 9.0f - (pawn[sel].pos_z - 1) * 2 },
				Vector3{ (-9.0f + (pawn[sel].pos_x + 1) * 2), 1.6f, (9.0f - (pawn[sel].pos_z - 1) * 2) - 1 },
				Vector3{ (-9.0f + (pawn[sel].pos_x + 1) * 2), 1.6f, (9.0f - (pawn[sel].pos_z - 1) * 2) + 1 }).hit) {
				pawn[sel].pos_z--;
				pawn[sel].pos_x++;
				tura = !tura;
			}
		}
	}

	if (!skip3 && (pawn[sel].pos_z - 1) >= 1 && (pawn[sel].pos_z - 1) <= 8 && (pawn[sel].pos_x - 1) >= 1 && (pawn[sel].pos_x - 1) <= 8) {
		DrawPlane(Vector3{ -9.0f + (pawn[sel].pos_x - 1) * 2 ,1.61f, 9.0f - (pawn[sel].pos_z - 1) * 2 }, Vector2{ 2,2 }, GREEN);
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			if (GetRayCollisionQuad(GetScreenToWorldRay(GetMousePosition(), camera),
				Vector3{ (-9.0f + (pawn[sel].pos_x - 1) * 2) - 1, 1.6f, 9.0f - (pawn[sel].pos_z - 1) * 2 },
				Vector3{ (-9.0f + (pawn[sel].pos_x - 1) * 2) + 1, 1.6f, 9.0f - (pawn[sel].pos_z - 1) * 2 },
				Vector3{ (-9.0f + (pawn[sel].pos_x - 1) * 2), 1.6f, (9.0f - (pawn[sel].pos_z - 1) * 2) - 1 },
				Vector3{ (-9.0f + (pawn[sel].pos_x - 1) * 2), 1.6f, (9.0f - (pawn[sel].pos_z - 1) * 2) + 1 }).hit) {
				pawn[sel].pos_z--;
				pawn[sel].pos_x--;
				tura = !tura;
			}
		}
	}

	for (int i = 0; i < 16; i++) {
		if (pawn[sel].pos_x == enemy[i].pos_x && pawn[sel].pos_z == enemy[i].pos_z) {
			enemy[i].pos_x = -1;
			enemy[i].pos_z = -1;
			enemy[i].hitbox = BoundingBox {0};
			enemy[i].taken = 1;
		}
	}

}          

int main ()
{

	SetConfigFlags(FLAG_MSAA_4X_HINT);

	InitWindow(800, 600, "Przelom");

	SearchAndSetResourceDir("resources");

	SetTargetFPS(60);

	camera.position = Vector3{ 4.0f, 8.0f, 8.0f };    // Pozycja kamery
	camera.target = Vector3{ 0.0f, 0.0f, 0.0f };      // punkt w ktorym patrzy sie kamera
	camera.up = Vector3{ 0.0f, 1.0f, 0.0f };          // Obrocenie kamery
	camera.fovy = 90.0f;                              // FOV kamery
	camera.projection = CAMERA_PERSPECTIVE;           // Typ perspektywy


	Model board = LoadModel("bord.obj");              //ladowanie modeli
	Model pawn = LoadModel("pawn.obj");

	Texture2D boardT = LoadTexture("texture2.png");         //ladowanie tekstury
	board.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = boardT;

	Shader light = LoadShader(TextFormat("lighting.vs", 330),     //ladowanie shadera
		TextFormat("lighting.fs", 330));

	light.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(light, "viewPos");    //dostarczanie shaderowi pozycji kamery

	float ambientVal[4] = { 0.1f, 0.1f, 0.1f, -10.0f };                       //globalne oswietlenie

	int ambientLoc = GetShaderLocation(light, "ambient");
	SetShaderValue(light, ambientLoc, ambientVal, SHADER_UNIFORM_VEC4);

	Light lights[MAX_LIGHTS] = { 0 };       
	lights[0] = CreateLight(LIGHT_POINT,Vector3 { 25, 50, 25 }, Vector3Zero(), WHITE, light);  //tworzenie punktu swiatla (slonce,zarowka)

	board.materials[0].shader = light;  //dostarczenie shaderowi infortmacji o typie materialu modeli
	pawn.materials[0].shader = light;

	Pawn white[16];    //tworzenie bialych pionkow

	int i = 0;

	for (int z = 1; z < 3; z++) {
		for (int x = 1; x < 9; x++) {
			white[i].pos_x = x; white[i].pos_z = z;
			i++;
		}
	}

	Pawn black[16];        //tworzenie czarnych pionkow

	i = 0;

	for (int z = 7; z < 9; z++) {
		for (int x = 1; x < 9; x++) {
			black[i].pos_x = x; black[i].pos_z = z;
			black[i].color = 1;
			i++;
		}
	}

	int selectedW = -1;     //numer wybranego pionka (-1 = zaden)
	int selectedB = -1;

	bool wWin = 0;
	bool bWin = 0;

	bool schowajText = 0;


	while (!WindowShouldClose())                 //glowna petla gry (1 petla = 1 klatka)
	{
		while (wWin == 0 && bWin == 0) {

			if (WindowShouldClose())     //wychodzenie z petli jesli gracz zamkna gre
				break;

			if (IsCursorHidden())                             //
				UpdateCamera(&camera, CAMERA_FREE);           //
			                                                  //
			if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {      //       ruch kamery przy przytrzymaniu prawego przycisku
				DisableCursor();                              // 
			}                                                 //
			else if (IsCursorHidden())                        //
				EnableCursor();                               //

				if (tura == 0 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {                       //wykrywanie, ktory bialy pionek zostal wybrany
					for (int i = 0; i < 16; i++) {
						if (GetRayCollisionBox(GetScreenToWorldRay(GetMousePosition(), camera), white[i].hitbox).hit) {
							selectedW = i;
							break;
						}
					}
				}

				if (tura == 1 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {                      //wykrywanie, ktory czarny pionek zostal wybrany
					for (int i = 0; i < 16; i++) {
						if (GetRayCollisionBox(GetScreenToWorldRay(GetMousePosition(), camera), black[i].hitbox).hit) {
							selectedB = i;
							break;
						}
					}
				}



				float cameraPos[3] = { camera.position.x, camera.position.y, camera.position.z };             
				SetShaderValue(light, light.locs[SHADER_LOC_VECTOR_VIEW], cameraPos, SHADER_UNIFORM_VEC3);     //ladowanie wartosci shaderow

				BeginDrawing();                //rysowanie klatki

				ClearBackground(RAYWHITE);     //tlo

				BeginMode3D(camera);           //rysowanie obiektow 3d

				BeginShaderMode(light);        //rysowanie shaderow

				DrawGrid(10, 20);              //rysowanie siatki 

				DrawModel(board, Vector3{ 0, 0.8, 0 }, 0.8, WHITE);    //rysowanie szachownicy


				for (int i = 0; i < 16; i++)
					DrawPawn(pawn, white[i]);

				for (int i = 0; i < 16; i++)
					DrawPawn(pawn, black[i]);

				EndShaderMode();

				if (selectedW != -1 && tura == 0 && !white[selectedW].taken)     //rysowanie siatki i kwadratow przy wyborze pionka
					DrawBoundingBox(white[selectedW].hitbox, GREEN);

				if (selectedB != -1 && tura == 1 && !black[selectedB].taken)
					DrawBoundingBox(black[selectedB].hitbox, GREEN);

				if (selectedW != -1 && tura == 0 && !white[selectedW].taken)
					WhiteMoves(selectedW, white, black);
				else if (selectedB != -1 && tura == 1 && !black[selectedB].taken)
					BlackMoves(selectedB, black, white);

				EndMode3D();

				DrawFPS(0, 0);

				if (tura == 0)
					DrawText("Tura Bialych", 0, 30, 40, BLACK);
				else
					DrawText("Tura Czarnych", 0, 30, 40, BLACK);

				if (schowajText == 0) {
					DrawText("Dojdz do rzedu najblizszego przeciwnikowi, aby wygrac", 0, 70, 15, BLACK);
					DrawText("LPM porusza pionkami", 0, 85, 15, BLACK);
					DrawText("ESC aby zakonczyc gre", 0, 100, 15, BLACK);
					DrawText("Nacisnij T aby schowac ten tekst", 0, 115, 15, BLACK);
					if (IsKeyPressed(KEY_T))
						schowajText = 1;
				}

				for (int i = 0; i < 16; i++) {     //sprawdzanie, czy ktorys z graczy wygral
					if (white[i].pos_z == 8) {
						wWin = 1;
					}
				}

				for (int i = 0; i < 16; i++) {
					if (black[i].pos_z == 0) {
						bWin = 1;
					}
				}

				EndDrawing();
		}

			if (wWin == 1) {
				BeginDrawing();
				DrawRectangle(0, 0, 800, 600, DARKBLUE);
				DrawText("Biale Wygrywaja", 200, 270, 50, RAYWHITE);
				EndDrawing();
			}

			if (bWin == 1) {
				BeginDrawing();
				DrawRectangle(0, 0, 800, 600, DARKBLUE);
				DrawText("Czarne Wygrywaja", 200, 270, 50, RAYWHITE);
				EndDrawing();
			}

	}

	UnloadShader(light);
	UnloadModel(board);
	UnloadModel(pawn);
	UnloadTexture(boardT);

	CloseWindow();
	return 0;
}
