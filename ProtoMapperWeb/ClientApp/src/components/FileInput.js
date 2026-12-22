import React, { useState } from 'react';
import '../styles/FileInput.css';

const FileInput = ({setFile, text}) => {
    const [fileName, setFileName] = useState();

    function fileChanged(event) {
        const file = event.target.files[0];

        if (file === undefined)
            return;

        setFileName(file.name);
        setFile(file);
    }

    return (
        <div className="file-input-container">
            <label className="button-link highlighted-button" htmlFor="file-input">{text}</label>
            <span className="italicized-text">{fileName || "None chosen"}</span>
            <input id="file-input" type="file" onChange={(event) => fileChanged(event)} hidden />
        </div>
    );
}

export default FileInput;