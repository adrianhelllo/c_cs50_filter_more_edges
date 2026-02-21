void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE image_n[height][width];

    int ker_x[] = {
        -1, 0, 1,
        -2, 0, 2,
        -1, 0, 1
    };

    int ker_y[] = {
        -1, -2, -1,
        0, 0, 0,
        1, 2, 1
    };

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // All surrounding cells
            int row_ind[] = {i-1, i, i+1};
            int cell_ind[] = {j-1, j, j+1};

            // Store each surrounding cell
            int surr_r[9];
            int surr_g[9];
            int surr_b[9];

            // Get surrounding cells
            for (int k = 0; k < 9; k++)
            {
                int row = (int) k / 3;
                int cell = k % 3;

                if (row_ind[row] < 0 || row_ind[row] > height - 1 || cell_ind[cell] < 0 || cell_ind[cell] > width - 1)
                {
                    surr_r[row*3 + cell] = 0;
                    surr_g[row*3 + cell] = 0;
                    surr_b[row*3 + cell] = 0;
                }
                else
                {
                    surr_r[row*3 + cell] = image[row_ind[row]][cell_ind[cell]].rgbtRed;
                    surr_g[row*3 + cell] = image[row_ind[row]][cell_ind[cell]].rgbtGreen;
                    surr_b[row*3 + cell] = image[row_ind[row]][cell_ind[cell]].rgbtBlue;
                }
            }

            // original R, G, B values multiplied by the corresponding element of the
            // Gx and Gy kernels of the surrounding 9 cells
            int gx_r = 0;
            int gx_g = 0;
            int gx_b = 0;

            int gy_r = 0;
            int gy_g = 0;
            int gy_b = 0;

            for (int k = 0; k < 9; k++)
            {
                 gx_r += surr_r[k] * ker_x[k];
                 gx_g += surr_g[k] * ker_x[k];
                 gx_b += surr_b[k] * ker_x[k];
            }

            for (int k = 0; k < 9; k++)
            {
                 gy_r += surr_r[k] * ker_y[k];
                 gy_g += surr_g[k] * ker_y[k];
                 gy_b += surr_b[k] * ker_y[k];
            }

            int r_new = round(sqrt(pow(gx_r, 2) + pow(gy_r, 2)));
            int g_new = round(sqrt(pow(gx_g, 2) + pow(gy_g, 2)));
            int b_new = round(sqrt(pow(gx_b, 2) + pow(gy_b, 2)));

            if (r_new > 255) {
                r_new = 255;
            }

            if (g_new > 255) {
                g_new = 255;
            }

            if (b_new > 255) {
                b_new = 255;
            }

            RGBTRIPLE p_new;

            p_new.rgbtRed = r_new;
            p_new.rgbtGreen = g_new;
            p_new.rgbtBlue = b_new;

            image_n[i][j] = p_new;
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = image_n[i][j];
        }
    }
    return;
}
