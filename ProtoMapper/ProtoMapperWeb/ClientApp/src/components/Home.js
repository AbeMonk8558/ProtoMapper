import React, { useState } from 'react';
import '../styles/Home.css';
import { NavLink } from 'react-router-dom';
import worldMap from "../media/worldMap.png"

const Home = () => {
    const praises = ["awesome", "godly", "supreme", "unfathomable", "record breaking", "esteemed"];
    const [prevPraise, setPrevPraise] = useState();
    const [praise, setPraise] = useState(praises[randomBetween(0, praises.length)]);

    function randomBetween(lowerBound=0, upperBound) {
        return Math.floor(lowerBound + Math.random() * (upperBound - lowerBound));
    }

    function cyclePraise() {
        let newPraiseIdx = randomBetween(0, praises.length);

        while (praises[newPraiseIdx] === prevPraise || praises[newPraiseIdx] === praise)
            newPraiseIdx = (newPraiseIdx + 1) % praises.length;

        setPrevPraise(praise);
        setPraise(praises[newPraiseIdx]);
    }

    return (
        <main>
            <div className="home-banner-container">
                <img src={worldMap} alt="World map banner" className="home-banner-image" />
                <h1 className="banner-header">Got an image of a map you'd like to easily edit? ProtoMapper's got you covered.</h1>
            </div>
            <div className="praise-cycle">
                <div>ProtoMapper is <br /><span className="logo-color-text bold-text">{praise}</span></div>
                <button type="button" onClick={cyclePraise}>&gt;</button>
            </div>
            <NavLink className="button-link highlighted-button home-main-button" to="/mapper">Access the mapper</NavLink>
        </main>
    );
}

export default Home;