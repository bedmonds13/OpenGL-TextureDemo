#pragma once
#include "GL/glut.h"
#include "stb_image.h"
#include <string>
#include <time.h>

/**
 * Texture class for loading and managing OpenGL textures
 * Uses stb_image library for loading image files (PNG, JPG, etc.)
 * Supports RGBA textures with alpha transparency
 */
class Texture
{
	// Image dimensions and format
	int width, height;      // Texture dimensions in pixels
	int nrChannels;         // Number of color channels (1=grayscale, 3=RGB, 4=RGBA)

	// Image data and OpenGL handles
	GLubyte* data;          // Pointer to raw image data (temporary, freed after upload)
	std::string filePath;   // Path to texture file
	GLuint id;              // OpenGL texture ID (0 = no texture generated)

public:
	/**
	 * Default constructor
	 * Sets default texture to mangekyo-sharingan.png
	 */
	Texture() : width(0), height(0), nrChannels(0),
	            filePath("include/resources/png/mangekyo-sharingan.png"),
	            data(nullptr), id(0) {}

	/**
	 * Constructor with custom texture path
	 * @param newPath Path to texture file (uses move semantics for efficiency)
	 */
	Texture(std::string&& newPath) : width(0), height(0), nrChannels(0),
	                                 filePath(newPath), id(0){}

	/**
	 * Load texture from file and upload to GPU
	 * Process:
	 * 1. Load image file using stb_image
	 * 2. Create OpenGL texture object
	 * 3. Upload image data to GPU
	 * 4. Generate mipmaps for better rendering at different scales
	 * 5. Free CPU-side image data
	 *
	 * Must be called after OpenGL context is created
	 */
	void GenerateTexture()
	{
		// Flip image vertically (OpenGL expects origin at bottom-left, images usually have top-left origin)
		stbi_set_flip_vertically_on_load(1);

		// Load image file with forced 4 channels (RGBA) for consistent alpha support
		data = stbi_load(filePath.c_str(), &width, &height, &nrChannels, 4);

		// Determine OpenGL format based on number of channels
		GLenum format;
		if (nrChannels == 1)
			format = GL_RED;        // Grayscale
		else if (nrChannels == 3)
			format = GL_RGB;        // RGB color
		else if (nrChannels == 4)
			format = GL_RGBA;       // RGBA color with alpha

		// Only proceed if image was loaded successfully
		if (data)
		{
			// Generate a new OpenGL texture ID
			glGenTextures(1, &id);

			// Bind texture for subsequent operations
			glBindTexture(GL_TEXTURE_2D, id);

			// Set texture environment mode to modulate (multiply with vertex colors)
			glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

			// Upload texture data to GPU
			// Parameters: target, mipmap level, internal format, width, height, border, format, type, data
			glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

			// Generate mipmaps (smaller versions of texture for distant rendering)
			// Improves performance and reduces aliasing artifacts
			gluBuild2DMipmaps(GL_TEXTURE_2D, 4, width, height, format, GL_UNSIGNED_BYTE, data);
		}

		// Free CPU memory (texture is now stored in GPU memory)
		stbi_image_free(data);
	}

	/**
	 * Bind this texture for rendering
	 * Makes this texture active for subsequent OpenGL draw calls
	 */
	void Bind()
	{
		if(id)
			glBindTexture(GL_TEXTURE_2D, id);
	}

	/**
	 * Check if texture is initialized
	 * NOTE: Logic appears inverted - returns true if texture EXISTS
	 * @return true if texture has been generated, false otherwise
	 */
	bool Empty()
	{
		return id != 0;
	}

	/**
	 * Destructor - clean up OpenGL texture
	 */
	~Texture()
	{
		if(id)
			glDeleteTextures(0, &id);
	}

	/**
	 * Get OpenGL texture ID
	 * @return OpenGL texture identifier
	 */
	GLuint get_ID()
	{
		return id;
	}
};
