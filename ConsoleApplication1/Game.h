#pragma once
#include <vector>
#include <cmath>
#include "GL/Glut.h"
#include "Texture.h"

/**
 * Main game class that manages rendering and game state
 * Handles a two-layer rendering system with background and rotating foreground texture
 */
class Game
{
	// Textures for rendering
	Texture background;         // Background texture (fills entire screen)
	Texture secondTexture;      // Foreground texture (rotates with variable speed)

	// Screen dimensions in logical units
	int screen_boundary_x;      // Horizontal boundary for orthographic projection
	int screen_boundary_y;      // Vertical boundary for orthographic projection

	// Rotation system with variable speed
	float rotation = 0;                 // Current rotation angle in degrees
	float rotationSpeed = 0;            // Current speed (varies based on sine wave)
	float speedPhase = 0;               // Phase angle for sine wave calculation (0 to 2π)
	float baseSpeed = 0.5f;             // Base rotation speed in degrees per frame
	float speedVariation = 0.5f;        // Amplitude of speed variation (speed oscillates ±this amount)
	float speedFrequency = 0.001f;      // How fast the speed oscillates (higher = faster pulsing)

public:
	long long old_t;  // Timestamp for frame timing

	// Default constructor - uses space-background.jpg
	Game() : background(Texture("include/resources/png/space-background.jpg")),
	         screen_boundary_x(500), screen_boundary_y(500),
	         old_t(glutGet(GLUT_ELAPSED_TIME)){}

	// Constructor with custom screen size - uses red-space.png background and sharingan texture
	Game(int x, int y) : background(Texture("include/resources/png/red-space.png")),
	                     secondTexture("include/resources/png/sharingan2-edit.png"),
	                     screen_boundary_x(x), screen_boundary_y(y),
	                     old_t(glutGet(GLUT_ELAPSED_TIME)){}

	/**
	 * Initialize OpenGL textures
	 * Must be called after OpenGL context is created
	 */
	void Initialize()
	{
		background.GenerateTexture();
		secondTexture.GenerateTexture();
	}

	/**
	 * Main update loop called every frame
	 * Updates timestamp and triggers rendering
	 */
	void Update()
	{
		old_t = glutGet(GLUT_ELAPSED_TIME);
		draw();
	}

	/**
	 * Main rendering function - draws all game elements
	 * Two-layer rendering: background (static) + foreground (rotating with variable speed)
	 */
	void draw()
	{
		// ========== LAYER 1: Background Texture ==========
		// Render full-screen background that fills entire window
		background.Bind();
		glBegin(GL_QUADS);
		// Map texture coordinates (0-1) to screen coordinates
		glTexCoord2f(0.0, 0.0); glVertex2f(-screen_boundary_x/2, -screen_boundary_y/2);  // Bottom-left
		glTexCoord2f(0.0, 1.0); glVertex2f(-screen_boundary_x/2, screen_boundary_y/2);   // Top-left
		glTexCoord2f(1.0, 1.0); glVertex2f(screen_boundary_x/2, screen_boundary_y/2);    // Top-right
		glTexCoord2f(1.0, 0.0); glVertex2f(screen_boundary_x/2, -screen_boundary_y/2);   // Bottom-right
		glEnd();

		// ========== LAYER 2: Rotating Foreground Texture ==========
		// Render centered texture with variable rotation speed and alpha blending
		secondTexture.Bind();

		// Calculate quad size (1/5 of screen size)
		int x = screen_boundary_x / 5;
		int y = screen_boundary_y / 5;

		// Save current transformation matrix
		glPushMatrix();

		// Apply rotation around Z-axis (perpendicular to screen)
		glRotatef(rotation, 0, 0, 1);

		// === Variable Speed Rotation System ===
		// Uses sine wave to create smooth acceleration/deceleration
		speedPhase += speedFrequency;  // Increment phase each frame

		// Calculate current speed: baseSpeed ± (sine wave * variation)
		// Result oscillates between (baseSpeed - speedVariation) and (baseSpeed + speedVariation)
		// Clamped to minimum of 0.01f to prevent negative rotation
		rotationSpeed = std::max((baseSpeed + (sin(speedPhase) * speedVariation)), 0.01f);

		// Update rotation angle by current speed
		rotation += rotationSpeed;

		// === Enable transparency for foreground texture ===
		float depth = 0.1f;  // Z-depth for layering
		glEnable(GL_DEPTH_TEST);   // Enable depth testing for proper layering
		glEnable(GL_BLEND);        // Enable color blending for transparency
		glEnable(GL_ALPHA_TEST);   // Enable alpha testing
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  // Standard alpha blending
		glColor4f(0.5, 1, 0.5, 0.5);  // Tint: R=0.5, G=1.0, B=0.5, Alpha=0.5 (semi-transparent)

		// Draw the rotating quad
		glBegin(GL_QUADS);
		glTexCoord2f(0.0, 0.0); glVertex3f(-x, -y, depth);  // Bottom-left
		glTexCoord2f(0.0, 1.0); glVertex3f(-x, y, depth);   // Top-left
		glTexCoord2f(1.0, 1.0); glVertex3f(x, y, depth);    // Top-right
		glTexCoord2f(1.0, 0.0); glVertex3f(x, -y, depth);   // Bottom-right
		glEnd();

		// Restore previous transformation matrix
		glPopMatrix();

		// Disable OpenGL states we enabled for this layer
		glDisable(GL_DEPTH_TEST);
		glDisable(GL_BLEND);
		glDisable(GL_ALPHA_TEST);
	}

	/**
	 * Handle keyboard input
	 * @param key ASCII value of pressed key
	 * @param mouseX Mouse X position when key was pressed
	 * @param mouseY Mouse Y position when key was pressed
	 */
	void Input(unsigned char key, int mouseX, int mouseY)
	{
		if (key == 27)  // ESC key
			exit(0);
	}

	// Placeholder for future background drawing functionality
	void drawBackground(){}

	~Game() { }
};
