export const apiRoute = ({controller, action}) => {
    return `api/${controller}/${(action === undefined) ? "" : action}`;
}