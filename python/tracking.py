import numpy as np
import pandas as pd
from skspatial.objects import Line, Plane, Vector, Point
from tqdm import tqdm

def fit_corryvreckan_straightline(hits, hit_indices, error_x=None, error_y=None):
    """Fit a 3D straight line using Corryvreckan's exact algorithm.
    
    This replicates the StraightLineTrack::fit() method from Corryvreckan.
    Uses weighted least squares with proper uncertainty treatment.
    
    Args:
        hits: Array of 3D hit positions (N×3)
        hit_indices: Layer indices corresponding to the hits
        error_x: Uncertainty in x direction for each hit (array or scalar)
        error_y: Uncertainty in y direction for each hit (array or scalar)
                If None, uses per-layer sensor resolution
        
    Returns:
        track (Line object), chi2, ndof
    """
    if error_x is None:
        error_x = 0.01 #10µm default
    if error_y is None:
        error_y = 0.01 #10µm default

    # Ensure errors are arrays
    if np.isscalar(error_x):
        error_x = np.full(len(hits), error_x)
    if np.isscalar(error_y):
        error_y = np.full(len(hits), error_y)
        
    # Extract coordinates
    hits = np.array(hits)
    x = hits[:, 0]
    y = hits[:, 1] 
    z = hits[:, 2]
    n_points = len(hits)

    # Error squares
    ex2 = error_x ** 2
    ey2 = error_y ** 2
    
    # Build matrices exactly as in Corryvreckan StraightLineTrack::fit()
    # 4x4 matrix: [x0, x_slope, y0, y_slope]
    mat = np.zeros((4, 4))
    vec = np.zeros(4)
    
    # Loop over all clusters and fill the matrices
    for i in range(n_points):
        # Fill the vector: [x/ex2, x*z/ex2, y/ey2, y*z/ey2]
        vec[0] += x[i] / ex2[i]          # x / ex2
        vec[1] += x[i] * z[i] / ex2[i]   # x * z / ex2
        vec[2] += y[i] / ey2[i]          # y / ey2
        vec[3] += y[i] * z[i] / ey2[i]   # y * z / ey2
        
        # Fill the matrix blocks
        # Top-left 2x2: x equations [[1/ex2, z/ex2], [z/ex2, z²/ex2]]
        mat[0, 0] += 1.0 / ex2[i]        # 1 / ex2
        mat[0, 1] += z[i] / ex2[i]       # z / ex2
        mat[1, 0] += z[i] / ex2[i]       # z / ex2
        mat[1, 1] += z[i] * z[i] / ex2[i] # z² / ex2
        
        # Bottom-right 2x2: y equations [[1/ey2, z/ey2], [z/ey2, z²/ey2]]
        mat[2, 2] += 1.0 / ey2[i]        # 1 / ey2
        mat[2, 3] += z[i] / ey2[i]       # z / ey2
        mat[3, 2] += z[i] / ey2[i]       # z / ey2
        mat[3, 3] += z[i] * z[i] / ey2[i] # z² / ey2
    
    # Check for singularities
    det = np.linalg.det(mat)
    if abs(det) < np.finfo(float).eps:
        raise ValueError("Matrix inversion in straight line fit failed - singular matrix")
    
    # Solve the system: mat * params = vec
    params = np.linalg.solve(mat, vec)
    
    # Extract track parameters: [x0, x_slope, y0, y_slope]
    x0 = params[0]
    x_slope = params[1]
    y0 = params[2]
    y_slope = params[3]
    
    # Calculate chi-squared exactly as in Corryvreckan
    chi2 = 0.0
    for i in range(n_points):
        # Calculate track prediction at z[i]
        track_x = x0 + x_slope * z[i]
        track_y = y0 + y_slope * z[i]
        
        # Calculate residuals
        dx = x[i] - track_x
        dy = y[i] - track_y
        
        # Add to chi-squared with proper weighting
        chi2 += (dx * dx / ex2[i]) + (dy * dy / ey2[i])
    
    # Degrees of freedom: Corryvreckan uses ndof = (n_clusters - 2) * 2
    # Each cluster provides 2 measurements (x,y), fit has 4 parameters
    ndof = max((n_points - 2) * 2, 1)
    
    # Create Line object for compatibility
    # Line through (x0, y0, 0) with direction (x_slope, y_slope, 1)
    point = Point([x0, y0, 0])
    direction = Vector([x_slope, y_slope, 1])
    track = Line(point=point, direction=direction)
    
    return track, chi2, ndof