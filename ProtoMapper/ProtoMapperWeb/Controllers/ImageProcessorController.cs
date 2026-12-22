using Microsoft.AspNetCore.Mvc;
using System.Net.Http.Headers;
using System.Net.Http;
using System.Linq;
using System.Threading.Tasks;
using Microsoft.Extensions.Primitives;
using ProtoMapperWeb.Binding;
using System.Xml.Linq;
using Microsoft.AspNetCore.Http;
using System.IO;
using Pmapper.External;
using System;
using ProtoMapperWeb.Sessions;
using ProtoMapperWeb.Functionality;
using ProtoMapperWeb.Objects;

namespace ProtoMapperWeb.Controllers
{
    // Using "[controller]" specifies that that part of the
    // route will be replaced with the name of the class minus the "Controller" at the end
    [ApiController]
    [Route("api/[controller]")]
    public class ImageProcessorController : ControllerBase
    {
        [HttpPost]
        [Consumes("multipart/form-data")]
        [Produces("application/json")]
        [Route("[action]")]
        public async Task<ActionResult> CreateSvg(MultipartFormData formData)
        {
            IFormFile? file = formData.GetFile("imageData");
            if (file == null)
                return BadRequest();

            byte[]? imageData = await formData.TryReadFileAsync(file);
            if (imageData == null)
                return BadRequest();

            (ExtPoint[][][] contours, ExtBBox bbox) = PMExtern.GetContours(imageData);

            MapData mapData = new(contours, bbox);
            HttpContext.Session.SetObject(SessionKeys.MapData, mapData);

            string geoJson = Procedures.SerializeContourDataToGeoJson(mapData, useIndents: true);
            Procedures.WriteTextToFile(@"C:\Users\alexa\Downloads\geoJson.json", geoJson);

            string csvData = Procedures.SerializeRegionDataToCsv(new double[contours.Length]);
            Procedures.WriteTextToFile(@"C:\Users\alexa\Downloads\geoData.csv", csvData);

            return new JsonResult(new { Svg = Procedures.ConstructSvg(mapData) });
        }

        [HttpGet]
        [Produces("application/json")]
        [Route("[action]")]
        public ActionResult GetExistingSvg()
        {
            MapData? mapData = HttpContext.Session.GetObject<MapData>(SessionKeys.MapData);

            string svg = "";
            bool dataExists = false;

            if (mapData != null)
            {
                svg = Procedures.ConstructSvg(mapData);
                dataExists = true;
            }

            return new JsonResult(new
            {
                DataExists = dataExists,
                Svg = svg
            });
        }

        [HttpPost]
        [Consumes("multipart/form-data")]
        [Produces("application/json")]
        [Route("[action]")]
        public ActionResult CreateCartogram(MultipartFormData formData)
        {
            MapData? mapData = HttpContext.Session.GetObject<MapData>(SessionKeys.MapData);

            if (mapData == null)
                return BadRequest();

            double[] data = new double[mapData.Contours.Length];
            for (int i = 0; i < data.Length; i++)
            {
                Random rand = new();
                data[i] = rand.Next(10, 31);
            }

            (ExtPoint[][][] cartogram, ExtBBox bbox) = PMExtern.GetCartogram(mapData.Contours, data, mapData.BBox);

            mapData.Contours = cartogram;
            mapData.BBox = bbox;

            return new JsonResult(new { Svg = Procedures.ConstructSvg(mapData) });
        }
    }
}