import React from 'react';
import '../styles/Navbar.css';
import { ReactComponent as LogoSvg } from '../media/logo.svg';
import { NavLink } from 'react-router-dom';

const Navbar = () => {
    return (
        <nav className="navbar">
            <div className="logo">
                <LogoSvg className="logo-img" />
                <NavLink className="logo-title bold-text" to="/"><span className="logo-color-text">Proto</span>Mapper</NavLink>
            </div>
            <div className="links">
                <NavLink className="normal-button button-link" to="/features">Features</NavLink>
                <NavLink className="highlighted-button button-link" to="/mapper">Mapper</NavLink>
            </div>
        </nav>
    );
}

export default Navbar;