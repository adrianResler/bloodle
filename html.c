#include <libxml/HTMLparser.h>
#include <libxml/uri.h>
#include <libxml/xpath.h>

// All node handles borrow from the document until bloodle_close.
xmlNode *bloodle_open(const char *html, size_t size) {
    htmlDocPtr doc = htmlReadMemory(html, (int)size, NULL, "UTF-8",
        HTML_PARSE_NONET | HTML_PARSE_NOERROR | HTML_PARSE_NOWARNING);
    if (!doc) return NULL;
    xmlNode *root = xmlDocGetRootElement(doc);
    if (!root) xmlFreeDoc(doc);
    return root;
}

void bloodle_close(xmlNode *root) { xmlFreeDoc(root->doc); }
xmlNode *bloodle_child(xmlNode *n) { return n->children; }
xmlNode *bloodle_next(xmlNode *n) { return n->next; }
const char *bloodle_tag(xmlNode *n) {
    if (n->type == XML_ELEMENT_NODE && xmlHasProp(n, BAD_CAST "hidden")) return "#ignore";
    return n->type == XML_ELEMENT_NODE ? (const char *)n->name :
           n->type == XML_TEXT_NODE ? "#text" : "#ignore";
}

xmlNode *bloodle_find(xmlNode *n, const char *path) {
    xmlXPathContext *ctx = xmlXPathNewContext(n->doc);
    if (!ctx) return NULL;
    ctx->node = n;
    xmlXPathObject *obj = xmlXPathEvalExpression(BAD_CAST path, ctx);
    xmlNode *match = obj ? xmlXPathNodeSetItem(obj->nodesetval, 0) : NULL;
    xmlXPathFreeObject(obj);
    xmlXPathFreeContext(ctx);
    return match;
}

// These results are owned strings, released after Blood copies them.
xmlChar *bloodle_text(xmlNode *n) { return xmlNodeGetContent(n); }
xmlChar *bloodle_classes(xmlNode *n) { return xmlGetProp(n, BAD_CAST "class"); }
xmlChar *bloodle_link(xmlNode *n, const char *base) {
    xmlChar *href = xmlGetProp(n, BAD_CAST "href");
    if (!href) return NULL;
    xmlChar *url = xmlBuildURI(href, BAD_CAST base);
    xmlFree(href);
    return url;
}
void bloodle_free(xmlChar *s) { xmlFree(s); }
