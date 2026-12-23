# Overview
This is the code from an old high school project I did around freshman year. The goal was to convert raster images of geographic maps that have some clear form of 
delineation between territories into editable SVG (Scalable Vector Graphics) representations. It used the OpenCV library (Open Computer Vision) in the backend
of a web application to do this. These SVGs would store each individual territory as a contour (line  describing its shape). While the build worked back in 2022 
when I built it, it was unfortunately a very messy build with poorly documented dependencies and 
virtually no clearly documented version history. After spending hours trying to get it running again, I eventually had to call it since there's only so much
time I can spend reviving an old, incomplete, incredibly messy repo. The biggest lesson I've learned from this project is the importance of very clear documentation
and version history keeping. If I'd done that, I might've been able to easily restore a previous working version without having to parse a version broken by new
features.

## Design Pipeline
I actually had a slideshow detailing this pretty well when I presented it in front of my engineering class back in 2022 or 23, but unfortunately that data was lost after my high school Google
account got deleted. Another lesson learned. Here is the rough design pipeline though, reformulated by ingesting this repo into Gemini and working with it to 
refresh my memory. All explanations were reviewed and edited by me and the diagram was generated with Gemini.
![ProtoMapper pipeline diagram](<Assets/Design Pipeline (Gemini Generated).jpeg>)
- First a raster image was uploaded from the front-end to the server
- The image was converted into an OpenCV readable format and converted to grayscale
- Image was run through a Gaussian blur with a 5x5 kernel
- Image was run through a Canny edge-detection algorithm to find the edges where brightness changes rapidly
- Image was run through a morphological closing operation that welds together adjacent lines in case a single boundary is counted twice (e.g. if the lines seperating territories in the image are thicker and so both sides are counted seperately by Canny)
- Image is run through a Zhang Suen line thinning algorithm that things out lines greater than a pixel thick
- Contours from the resulting OpenCV Mat are extracted into vector representations
- To deal with territories surrounding enclaves (and that thus have two unconnected contours), child contours (those fully inside others) are grouped with parent contours
- Contours are converted into an SVG file format to be displayed in browser

Architecture: ASP.NET API backend interfacing with C++/CLI OpenCV code. React-based front-end.

## Working Build Features
Here are all the features that functioned when the build was at its prime:

- Single-page front end with sessions that persisted across a browser
- Ability to upload a raster image of a map and receive an editable SVG with all territories delineated and seperated
- Ability to select and custom recolor every territory on the SVG with a front-end UI to do so

## Limitations
- Cartogram generation was a work in progress that never got completed, and is partly the reason the app is currently bugged
- The algorithm would only work cleanly on maps without a lot of noise (think basic political maps), such as artistic features or topology

## Credits
Even though this feature isn't fully functional, the cartogram generation algorithm was taken from a C library (Go Cart) at the repo below, and the algorithm
(flow-based cartogram generation) is credited to the paper and authors cited.
- https://github.com/GitPaci/go_cart (Go Cart)
- M.T. Gastner,V. Seguy, & P. More,  Fast flow-based algorithm for creating density-equalizing map projections, Proc. Natl. Acad. Sci. U.S.A. 115 (10) E2156-E2164, https://doi.org/10.1073/pnas.1712674115 (2018).

Zhang Suen thinning algorithm adapted from code found at this site:
- https://rosettacode.org/wiki/Zhang-Suen_thinning_algorithm#
