using Pmapper.External;
using System.Drawing;
using System.Text;
using System.Xml.Linq;
using Newtonsoft.Json;
using ProtoMapperWeb.Objects;

namespace ProtoMapperWeb.Functionality
{
    public static class Procedures
    {
        private static void AddContourToSvg(HtmlBuilder svg, ExtPoint start, ExtPoint[] contour)
        {
            svg.AddText("m");

            ExtPoint prev = start;

            for (int i = 0; i < contour.Length; i++)
            {
                ExtPoint relative = contour[i] - prev;

                string xSept = (relative.X >= 0f) ? " " : "-";
                string ySept = (relative.Y >= 0f) ? " " : "-";

                if (i == 0 && xSept == " ")
                    xSept = "";

                svg.AddText($"{xSept}{Math.Abs(relative.X)}{ySept}{Math.Abs(relative.Y)}");

                prev = contour[i];
            }

            svg.AddText("z");
        }

        public static string ConstructSvg(MapData mapData)
        {
            HtmlBuilder svg = new();

            svg.AddOpeningTag("svg");
            svg.AddAttribute("viewBox", $"{mapData.BBox.MinX} {mapData.BBox.MinY} {mapData.BBox.MaxX} {mapData.BBox.MaxY}");
            svg.EndOpeningTag();

            for (int i = 0; i < mapData.Contours.Length; i++)
            {
                svg.AddOpeningTag("path");
                svg.AddAttribute("id", $"elem-{i}");

                svg.AddAttribute("d");

                for (int j = 0; j < mapData.Contours[i].Length; j++)
                {
                    ExtPoint start = (j == 0) ? new ExtPoint(0, 0) : mapData.Contours[i][j - 1][0];

                    AddContourToSvg(svg, start, mapData.Contours[i][j]);
                }

                svg.EndAttribute();
                svg.EndOpeningTag(false);
            }

            svg.AddClosingTag();

            return svg.HtmlString;
        }

        public static string SerializeContourDataToJson(MapData mapData, bool useIndents = false)
        {
            return JsonConvert.SerializeObject(new
            {
                Contours = mapData.Contours,
                BBox = mapData.BBox
            }, (useIndents) ? Formatting.Indented : Formatting.None);
        }

        public static string SerializeContourDataToGeoJson(MapData mapData, bool useIndents = false)
        {
            GeoJsonFeatureCollection featureCollection = new();
            featureCollection.BBox = new int[4] { mapData.BBox.MinX, mapData.BBox.MinY, mapData.BBox.MaxX, mapData.BBox.MaxY };

            int ctr = 1;
            foreach (ExtPoint[][] contour in mapData.Contours)
            {
                GeoJsonFeature feature = new()
                {
                    Geometry = new GeoJsonPolygon(contour),
                    Id = ctr,
                    Properties = new GeoJsonFeatureProperties()
                };
                feature.Properties.AddProperty("Name", $"Name_{ctr}");

                featureCollection.AddFeature(feature);
                ctr++;
            }

            return featureCollection.Serialize(useIndents);
        }

        // Todo: Make CSV data serialization not random -- actually use data argument
        public static string SerializeRegionDataToCsv(double[] data)
        {
            StringBuilder csvString = new();
            csvString.AppendLine("Region.Id,Region.Data,Region.Name");

            Random rand = new();
            int ctr = 1;
            foreach (double dataForRegion in data)
            {
                csvString.AppendLine($"{ctr},{rand.Next(1, 101)},Name_{ctr}");
                ctr++;
            }

            return csvString.ToString();
        }

        public static async void WriteTextToFile(string fileName, string text)
        {
            using (StreamWriter sw = new(new FileStream(fileName, FileMode.Create)))
            {
                using (StringReader sr = new(text))
                {
                    string? line = line = await sr.ReadLineAsync();

                    while (line != null)
                    {
                        await sw.WriteLineAsync(line);
                        line = await sr.ReadLineAsync();
                    }
                }
            }
        }
    }
}
