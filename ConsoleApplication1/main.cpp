/**
 * OpenGL Game Application - Entry Point and Main Loop
 *
 * This application creates an OpenGL window with a two-layer rendering system:
 * - Background layer: Static full-screen texture
 * - Foreground layer: Rotating texture with variable speed (accelerates/decelerates)
 *
 * Controls:
 * - ESC: Exit application
 */

#include "GL/glut.h"
#include "Game.h"

// Screen dimensions in pixels (also used for orthographic projection bounds)
int SCREEN_WIDTH = 1420, SCREEN_HEIGHT = 1420;

// Global game instance
Game NewGame(SCREEN_WIDTH, SCREEN_HEIGHT);

/**
 * Window configuration (unused - keeping for potential future use)
 */
void Window()
{
	glutInitWindowSize(500, 500);
}

/**
 * Keyboard input callback - delegates to Game class
 * @param key ASCII code of pressed key
 * @param mouseX Mouse X position at time of key press
 * @param mouseY Mouse Y position at time of key press
 */
void keyboard(unsigned char key, int mouseX , int mouseY )
{
	NewGame.Input(key, mouseX, mouseY);
}

/**
 * Random number generator utility
 * NOTE: Uses time(NULL) for seed which may cause issues if called multiple times per second
 * @param from Minimum value (inclusive)
 * @param to Maximum value range (exclusive)
 * @return Random number in range [from, from+to)
 */
int RandomNumberGenerator(int from, int to)
{
	srand(time(NULL));
	int num = rand() % to + from;
	return num;
}

/**
 * Main display callback - called every frame by GLUT
 * Handles the complete rendering pipeline:
 * 1. Clear buffers
 * 2. Enable texturing
 * 3. Render game (background + rotating foreground)
 * 4. Clean up OpenGL state
 * 5. Request next frame
 */
void display()
{
	// Clear color and depth buffers from previous frame
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Set texture environment mode to MODULATE (multiply texture with vertex colors)
	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

	// Enable 2D texturing for this frame
	glEnable(GL_TEXTURE_2D);

	// Update and render the game
	NewGame.Update();

	// Disable texturing (clean state for next frame)
	glDisable(GL_TEXTURE_2D);

	// Wait for all OpenGL commands to complete
	glFinish();

	// Request another display callback (creates continuous rendering loop)
	glutPostRedisplay();
}

/**
 * Initialize OpenGL state and game resources
 * Sets up:
 * - Orthographic projection (2D view)
 * - Clear color (red background)
 * - Depth testing
 * - Game textures
 */
void init()
{
	// Set up 2D orthographic projection centered at origin
	// Maps screen coordinates from (-SCREEN_WIDTH/2, -SCREEN_HEIGHT/2) to (SCREEN_WIDTH/2, SCREEN_HEIGHT/2)
	gluOrtho2D(-SCREEN_WIDTH/2, SCREEN_WIDTH/2, -SCREEN_HEIGHT/2, SCREEN_HEIGHT/2);

	// Set clear color to red (R=1.0, G=0.0, B=0.0, A=1.0)
	glClearColor(1.0f, 0.0f, 0.0f, 1.0f);

	// Clear buffers with the clear color
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Enable depth testing for proper layering of 3D objects
	glEnable(GL_DEPTH_TEST);

	// Initialize game resources (load and generate textures)
	NewGame.Initialize();
}

/**
 * Create and configure the GLUT window
 * Sets up:
 * - Display mode: Single buffering, RGBA color, depth buffer
 * - Window size
 * - Window title
 */
void GameWindow()
{
	// Configure display mode:
	// - GLUT_DEPTH: Enable depth buffer for 3D rendering
	// - GLUT_SINGLE: Single buffering (may cause flicker, but simpler)
	// - GLUT_RGBA: RGBA color mode with alpha channel
	glutInitDisplayMode(GLUT_DEPTH|GLUT_SINGLE|GLUT_RGBA);

	// Set window size in pixels
	glutInitWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);

	// Create window with title
	glutCreateWindow("Game");
}

/**
 * Application entry point
 * Initializes GLUT, creates window, sets up callbacks, and starts main loop
 */
int main(int argc, char* argv[])
{
	// Initialize GLUT with command line arguments
	glutInit(&argc, argv);

	// Create and configure the game window
	GameWindow();

	// Initialize OpenGL state and game resources
	init();

	// Register callback functions
	glutDisplayFunc(display);      // Called for rendering each frame
	glutKeyboardFunc(keyboard);    // Called when a key is pressed

	// Enter the GLUT event processing loop (never returns)
	glutMainLoop();

	return 0;
}
