var builder = WebApplication.CreateBuilder(args);
int sessionTimeout = builder.Configuration.GetSection("SessionSettings:SessionTimeout").Get<int>();

// Add services to the container.

//builder.Services.AddControllersWithViews();
builder.Services.AddControllers();

builder.Services.AddDistributedMemoryCache();

builder.Services.AddSession((options) =>
{
    options.IdleTimeout = TimeSpan.FromMinutes(sessionTimeout);
    options.Cookie.HttpOnly = true; // Client-side script cannot modify cookie
    options.Cookie.IsEssential = true;
});

builder.Services.AddEndpointsApiExplorer();
builder.Services.AddSwaggerGen();

var app = builder.Build();

// Configure the HTTP request pipeline.
if (!app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();

    // The default HSTS value is 30 days. You may want to change this for production scenarios, see https://aka.ms/aspnetcore-hsts.
    app.UseHsts();
}

app.UseHttpsRedirection();
//app.UseStaticFiles();
//app.UseRouting();

app.UseSession();

//app.MapControllerRoute(
//    name: "default",
//    pattern: "{controller}/{action=Index}/{id?}");

//app.MapFallbackToFile("index.html");

app.MapControllers();

app.Run();
