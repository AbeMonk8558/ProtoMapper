import Home from "./components/Home";
import Mapper from "./components/Mapper";
import Features from "./components/Features";

const AppRoutes = [
  {
    index: true,
    element: <Home />
  },
  {
    path: "/mapper",
    element: <Mapper />
  },
  {
    path: "/features",
    element: <Features />
  }
];

export default AppRoutes;
