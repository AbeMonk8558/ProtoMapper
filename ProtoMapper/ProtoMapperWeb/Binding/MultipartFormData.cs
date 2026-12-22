using Microsoft.AspNetCore.Http;
using Microsoft.AspNetCore.Mvc;
using System.IO;
using System.Threading.Tasks;

namespace ProtoMapperWeb.Binding
{
    [ModelBinder(typeof(MultipartFormDataBinder))]
    public class MultipartFormData
    {
        public readonly IFormCollection FormCollection;

        public MultipartFormData(IFormCollection formCollection)
        {
            FormCollection = formCollection;
        }

        public string? GetKey(string name) => FormCollection[name];

        public IFormFile? GetFile(string name) => FormCollection.Files[name];

        public async Task<byte[]?> TryReadFileAsync(IFormFile file)
        {
            using Stream stream = file.OpenReadStream();
            byte[] buffer = new byte[file.Length];

            await stream.ReadAsync(buffer);

            return buffer;
        }

        public async Task<byte[]?> TryReadFileAsync(string name)
        {
            IFormFile? file = GetFile(name);

            if (file == null)
                return null;

            return await TryReadFileAsync(file);
        }
    }
}
