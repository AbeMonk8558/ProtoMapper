#include "functionality.hpp"
#include "pmapper.hpp"

#pragma RUNTIME_TYPE

namespace Pmapper
{
	const CvPoint pixelNeighbors_[] = { CvPoint(0, -1), CvPoint(1, -1), CvPoint(1, 0), CvPoint(1, 1),
		CvPoint(0, 1), CvPoint(-1, 1), CvPoint(-1, 0), CvPoint(-1, -1) }; // Used for getting pixel neighbors of a central pixel

	std::tuple<int, int> countNeighborsAndTransitions(const cv::Mat& source, const CvPoint& pos)
	{
		int neighbors = 0, transitions = 0;
		size_t len = sizeof(pixelNeighbors_) / sizeof(pixelNeighbors_[0]);

		for (int i = 0; i < len; i++)
		{
			CvPoint neighbor = cvPointAdd(pos, pixelNeighbors_[i]);

			if (source.at<bool>(neighbor))
			{
				neighbors++;

				/* "(i + len - 1) % len" -- classic circular array indexing. Doesn't use the seemingly obvious "i - 1" because negative numbers
				   would break the indexer. */
				CvPoint prevNeighbor(pos.x + pixelNeighbors_[(i + len - 1) % len].x, pos.y + pixelNeighbors_[(i + len - 1) % len].y);
				if (!source.at<bool>(prevNeighbor))
					transitions++;
			}
		}

		return { neighbors, transitions };
	}

	bool backgroundCheck(const cv::Mat& source, const CvPoint& pos, int step)
	{
		switch (step)
		{
			case 0:
					//At least one of P2, P4, and P6
				return (!source.at<bool>(cvPointAdd(pos, pixelNeighbors_[0]))
					|| !source.at<bool>(cvPointAdd(pos, pixelNeighbors_[2]))
					|| !source.at<bool>(cvPointAdd(pos, pixelNeighbors_[4])))
					// At least one of P4, P6, and P8
					&& (!source.at<bool>(cvPointAdd(pos, pixelNeighbors_[2]))
					|| !source.at<bool>(cvPointAdd(pos, pixelNeighbors_[4]))
					|| !source.at<bool>(cvPointAdd(pos, pixelNeighbors_[6])));
			case 1:
					//At least one of P2, P4, and P8
				return (!source.at<bool>(cvPointAdd(pos, pixelNeighbors_[0]))
					|| !source.at<bool>(cvPointAdd(pos, pixelNeighbors_[2]))
					|| !source.at<bool>(cvPointAdd(pos, pixelNeighbors_[6])))
					// At least one of P2, P6, and P8
					&& (!source.at<bool>(cvPointAdd(pos, pixelNeighbors_[0]))
					|| !source.at<bool>(cvPointAdd(pos, pixelNeighbors_[4]))
					|| !source.at<bool>(cvPointAdd(pos, pixelNeighbors_[6])));
			default:
				throw "Step must be either 0 or 1.";
		}
	}
	
	void zhangSuen(const cv::InputArray source, cv::OutputArray dest, ArrayComparisonMode comparisonMode)
	{
		auto [input, output] = cvGetAndPreprocessMats(source, dest, comparisonMode, ComparisonType::Binary);

		uchar step = 0;
		bool hasChanged = true;
		std::queue<CvPoint> toBackground;

		while (hasChanged || step == 0)
		{
			hasChanged = false;

			for (int y = 1; y < output.rows - 1; y++)
			{
				for (int x = 1; x < output.cols - 1; x++)
				{
					CvPoint pixel(x, y);

					if (!output.at<uchar>(pixel))
						continue;

					auto [neighbors, transitions] = countNeighborsAndTransitions(output, pixel);
					if (neighbors < 2 || neighbors > 6 || transitions != 1)
						continue;

					if (!backgroundCheck(output, pixel, step))
						continue;

					toBackground.emplace(x, y);
					hasChanged = true;
				}
			}

			while (!toBackground.empty())
			{
				output.at<uchar>(toBackground.front()) = 0;
				toBackground.pop();
			}

			step = abs(step - 1);
		}
	}
}