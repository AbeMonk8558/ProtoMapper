using Pmapper.External;

namespace ProtoMapperWeb.Objects
{
    public class MapData
    {
        public ExtPoint[][][] Contours { get; set; }
        public ExtBBox BBox { get; set; }

        public MapData(ExtPoint[][][] contours, ExtBBox bbox)
        {
            Contours = contours;
            BBox = bbox;
        }
    }
}
