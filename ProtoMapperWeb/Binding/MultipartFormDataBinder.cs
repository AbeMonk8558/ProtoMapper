using Microsoft.AspNetCore.Http;
using Microsoft.AspNetCore.Mvc.ModelBinding;
using System.Threading.Tasks;

namespace ProtoMapperWeb.Binding
{
    public class MultipartFormDataBinder : IModelBinder
    {
        public async Task BindModelAsync(ModelBindingContext bindingContext)
        {
            HttpRequest request = bindingContext.HttpContext.Request;

            if (!request.HasFormContentType)
            {
                bindingContext.Result = ModelBindingResult.Failed();
                return;
            }

            IFormCollection formCollection = await request.ReadFormAsync();
            bindingContext.Result = ModelBindingResult.Success(new MultipartFormData(formCollection));
        }
    }
}
