#include <math.h>

#include "helpers.h"

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int average = (int) round(
                (image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0);

            image[i][j].rgbtRed = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtBlue = average;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            int tempRed = image[i][width - j - 1].rgbtRed;
            int tempGreen = image[i][width - j - 1].rgbtGreen;
            int tempBlue = image[i][width - j - 1].rgbtBlue;

            image[i][width - j - 1].rgbtRed = image[i][j].rgbtRed;
            image[i][width - j - 1].rgbtGreen = image[i][j].rgbtGreen;
            image[i][width - j - 1].rgbtBlue = image[i][j].rgbtBlue;

            image[i][j].rgbtRed = tempRed;
            image[i][j].rgbtGreen = tempGreen;
            image[i][j].rgbtBlue = tempBlue;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int redSum = 0, greenSum = 0, blueSum = 0;
            int count = 0;

            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    int ni = i + di;
                    int nj = j + dj;

                    if (ni >= 0 && ni < height && nj >= 0 && nj < width)
                    {
                        redSum += copy[ni][nj].rgbtRed;
                        greenSum += copy[ni][nj].rgbtGreen;
                        blueSum += copy[ni][nj].rgbtBlue;
                        count++;
                    }
                }
            }

            image[i][j].rgbtRed = (int) round((float) redSum / count);
            image[i][j].rgbtGreen = (int) round((float) greenSum / count);
            image[i][j].rgbtBlue = (int) round((float) blueSum / count);
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int Gx_red = 0, Gx_green = 0, Gx_blue = 0;
            int Gy_red = 0, Gy_green = 0, Gy_blue = 0;

            int Gx_weights[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};

            int Gy_weights[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    int ni = i + di;
                    int nj = j + dj;

                    int pixel_red = 0, pixel_green = 0, pixel_blue = 0;

                    if (ni >= 0 && ni < height && nj >= 0 && nj < width)
                    {
                        pixel_red = copy[ni][nj].rgbtRed;
                        pixel_green = copy[ni][nj].rgbtGreen;
                        pixel_blue = copy[ni][nj].rgbtBlue;
                    }

                    Gx_red += pixel_red * Gx_weights[di + 1][dj + 1];
                    Gx_green += pixel_green * Gx_weights[di + 1][dj + 1];
                    Gx_blue += pixel_blue * Gx_weights[di + 1][dj + 1];

                    Gy_red += pixel_red * Gy_weights[di + 1][dj + 1];
                    Gy_green += pixel_green * Gy_weights[di + 1][dj + 1];
                    Gy_blue += pixel_blue * Gy_weights[di + 1][dj + 1];
                }
            }

            int tmpRed = (int) round(sqrt(Gx_red * Gx_red + Gy_red * Gy_red));
            int tmpGreen = (int) round(sqrt(Gx_green * Gx_green + Gy_green * Gy_green));
            int tmpBlue = (int) round(sqrt(Gx_blue * Gx_blue + Gy_blue * Gy_blue));

            image[i][j].rgbtRed = tmpRed > 255 ? 255 : tmpRed;
            image[i][j].rgbtGreen = tmpGreen > 255 ? 255 : tmpGreen;
            image[i][j].rgbtBlue = tmpBlue > 255 ? 255 : tmpBlue;
        }
    }
    return;
}
